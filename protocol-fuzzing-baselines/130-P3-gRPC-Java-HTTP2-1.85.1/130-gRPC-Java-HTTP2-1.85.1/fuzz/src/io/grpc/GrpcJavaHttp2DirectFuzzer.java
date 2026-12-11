package io.grpc;

import com.code_intelligence.jazzer.api.BugDetectors;
import com.code_intelligence.jazzer.api.SilentCloseable;
import io.grpc.netty.shaded.io.grpc.netty.NettyServerBuilder;
import io.grpc.stub.ServerCalls;
import io.grpc.stub.StreamObserver;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.stream.Collectors;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicLong;

/** Sends each fuzz input in a real HTTP/2 request to an embedded gRPC-Java server. */
public final class GrpcJavaHttp2DirectFuzzer {
  private static final byte[] PREFACE =
      "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n".getBytes(StandardCharsets.US_ASCII);
  private static final String METHOD_NAME = "fuzz.Service/Call";
  private static final Metadata.Key<byte[]> FUZZ_HEADER =
      Metadata.Key.of("x-fuzz-bin", Metadata.BINARY_BYTE_MARSHALLER);
  private static final AtomicLong connections = new AtomicLong();
  private static final AtomicLong clientBytes = new AtomicLong();
  private static final AtomicLong clientFrames = new AtomicLong();
  private static final AtomicLong serverFrames = new AtomicLong();
  private static final AtomicLong serviceCalls = new AtomicLong();
  private static final AtomicLong targetParserCalls = new AtomicLong();
  private static final AtomicLong socketErrors = new AtomicLong();
  private static final Server server = startServer();

  private GrpcJavaHttp2DirectFuzzer() {}

  private static Server startServer() {
    MethodDescriptor.Marshaller<byte[]> marshaller = new MethodDescriptor.Marshaller<byte[]>() {
      @Override public InputStream stream(byte[] value) {
        return new ByteArrayInputStream(value);
      }
      @Override public byte[] parse(InputStream stream) {
        try { return stream.readAllBytes(); }
        catch (IOException e) { throw new IllegalStateException(e); }
      }
    };
    MethodDescriptor<byte[], byte[]> method = MethodDescriptor.<byte[], byte[]>newBuilder()
        .setType(MethodDescriptor.MethodType.BIDI_STREAMING)
        .setFullMethodName(METHOD_NAME)
        .setRequestMarshaller(marshaller)
        .setResponseMarshaller(marshaller)
        .build();
    ServerServiceDefinition service = ServerServiceDefinition.builder("fuzz.Service")
        .addMethod(method, ServerCalls.asyncBidiStreamingCall(
            new ServerCalls.BidiStreamingMethod<byte[], byte[]>() {
              @Override public StreamObserver<byte[]> invoke(StreamObserver<byte[]> response) {
                return new StreamObserver<byte[]>() {
                  @Override public void onNext(byte[] value) {}
                  @Override public void onError(Throwable error) {}
                  @Override public void onCompleted() {
                    response.onNext(new byte[0]);
                    response.onCompleted();
                  }
                };
              }
            }))
        .build();
    ServerInterceptor countAndParse = new ServerInterceptor() {
      @Override public <ReqT, RespT> ServerCall.Listener<ReqT> interceptCall(
          ServerCall<ReqT, RespT> call, Metadata headers,
          ServerCallHandler<ReqT, RespT> next) {
        byte[] value = headers.get(FUZZ_HEADER);
        if (value != null) {
          serviceCalls.incrementAndGet();
          GrpcJavaMetadataFuzzer.parseOne(value);
          targetParserCalls.incrementAndGet();
        }
        return next.startCall(call, headers);
      }
    };
    try {
      Server started = NettyServerBuilder.forAddress(new InetSocketAddress("127.0.0.1", 0))
          .addService(ServerInterceptors.intercept(service, countAndParse))
          .build().start();
      Runtime.getRuntime().addShutdownHook(new Thread(() -> {
        started.shutdownNow();
        try { started.awaitTermination(5, TimeUnit.SECONDS); }
        catch (InterruptedException e) { Thread.currentThread().interrupt(); }
        printStats("DIRECT_TCP_HTTP2_FINAL");
      }));
      return started;
    } catch (IOException e) {
      throw new ExceptionInInitializerError(e);
    }
  }

  public static void fuzzerTestOneInput(byte[] rawInput) {
    byte[] input = rawInput.length > 4096 ? Arrays.copyOf(rawInput, 4096) : rawInput;
    try {
      if (Boolean.getBoolean("grpc.java.jazzer.runtime")) {
        try (SilentCloseable ignored = BugDetectors.allowNetworkConnections(
            (host, port) -> (host.equals("localhost") || host.equals("127.0.0.1"))
                && port == server.getPort())) {
          exchange(input);
        }
      } else {
        exchange(input);
      }
    } catch (IOException e) {
      socketErrors.incrementAndGet();
      throw new IllegalStateException("loopback HTTP/2 exchange failed", e);
    }
  }

  private static void exchange(byte[] input) throws IOException {
    byte[] hpack = makeHeaders(input, server.getPort());
    try (Socket socket = new Socket()) {
      socket.connect(new InetSocketAddress("127.0.0.1", server.getPort()), 2000);
      socket.setSoTimeout(3000);
      connections.incrementAndGet();
      OutputStream out = socket.getOutputStream();
      DataInputStream in = new DataInputStream(socket.getInputStream());
      out.write(PREFACE);
      clientBytes.addAndGet(PREFACE.length);
      writeFrame(out, 4, 0, 0, new byte[0]); // SETTINGS
      clientFrames.incrementAndGet();
      Frame initial = readFrame(in);
      serverFrames.incrementAndGet();
      if (initial.type == 4 && (initial.flags & 1) == 0) {
        writeFrame(out, 4, 1, 0, new byte[0]); // SETTINGS ACK
        clientFrames.incrementAndGet();
      }
      writeFrame(out, 1, 4, 1, hpack); // HEADERS, END_HEADERS
      clientFrames.incrementAndGet();
      clientBytes.addAndGet(9L + hpack.length);
      writeFrame(out, 0, 1, 1, new byte[] {0, 0, 0, 0, 0}); // empty gRPC message, END_STREAM
      clientFrames.incrementAndGet();
      clientBytes.addAndGet(14);

      boolean streamFinished = false;
      for (int i = 0; i < 32 && !streamFinished; i++) {
        Frame frame = readFrame(in);
        serverFrames.incrementAndGet();
        if (frame.type == 4 && (frame.flags & 1) == 0) {
          writeFrame(out, 4, 1, 0, new byte[0]);
          clientFrames.incrementAndGet();
        }
        streamFinished = frame.type == 3 || frame.type == 7
            || (frame.type == 1 && (frame.flags & 1) != 0)
            || (frame.type == 0 && (frame.flags & 1) != 0);
      }
      if (!streamFinished) throw new IOException("server did not finish the HTTP/2 stream");
    }
  }

  private static byte[] makeHeaders(byte[] input, int port) throws IOException {
    ByteArrayOutputStream h = new ByteArrayOutputStream();
    h.write(0x83); // :method POST
    h.write(0x86); // :scheme http
    literalIndexedName(h, 4, "/" + METHOD_NAME); // :path
    literalIndexedName(h, 1, "127.0.0.1:" + port); // :authority
    literalIndexedName(h, 31, "application/grpc"); // content-type
    literalNewName(h, "te", "trailers");
    literalNewName(h, "grpc-timeout", "1S");
    literalNewName(h, "x-fuzz-bin", java.util.Base64.getEncoder().encodeToString(input));
    return h.toByteArray();
  }

  private static void literalIndexedName(ByteArrayOutputStream out, int index, String value)
      throws IOException {
    writeInteger(out, 4, 0, index);
    writeString(out, value.getBytes(StandardCharsets.US_ASCII));
  }

  private static void literalNewName(ByteArrayOutputStream out, String name, String value)
      throws IOException {
    writeInteger(out, 4, 0, 0);
    writeString(out, name.getBytes(StandardCharsets.US_ASCII));
    writeString(out, value.getBytes(StandardCharsets.US_ASCII));
  }

  private static void writeString(ByteArrayOutputStream out, byte[] value) {
    writeInteger(out, 7, 0, value.length); // Huffman bit is clear.
    out.write(value, 0, value.length);
  }

  private static void writeInteger(ByteArrayOutputStream out, int prefixBits, int prefix, int value) {
    int max = (1 << prefixBits) - 1;
    if (value < max) {
      out.write(prefix | value);
      return;
    }
    out.write(prefix | max);
    int remaining = value - max;
    while (remaining >= 128) {
      out.write((remaining & 0x7f) | 0x80);
      remaining >>>= 7;
    }
    out.write(remaining);
  }

  private static void writeFrame(OutputStream out, int type, int flags, int streamId, byte[] payload)
      throws IOException {
    int n = payload.length;
    out.write((n >>> 16) & 0xff);
    out.write((n >>> 8) & 0xff);
    out.write(n & 0xff);
    out.write(type);
    out.write(flags);
    out.write((streamId >>> 24) & 0x7f);
    out.write((streamId >>> 16) & 0xff);
    out.write((streamId >>> 8) & 0xff);
    out.write(streamId & 0xff);
    out.write(payload);
    out.flush();
  }

  private static Frame readFrame(DataInputStream in) throws IOException {
    int b0 = in.readUnsignedByte();
    int b1 = in.readUnsignedByte();
    int b2 = in.readUnsignedByte();
    int length = (b0 << 16) | (b1 << 8) | b2;
    int type = in.readUnsignedByte();
    int flags = in.readUnsignedByte();
    int streamId = in.readInt() & 0x7fffffff;
    byte[] payload = new byte[length];
    in.readFully(payload);
    return new Frame(type, flags, streamId, payload);
  }

  private static final class Frame {
    final int type;
    final int flags;
    @SuppressWarnings("unused") final int streamId;
    @SuppressWarnings("unused") final byte[] payload;
    Frame(int type, int flags, int streamId, byte[] payload) {
      this.type = type; this.flags = flags; this.streamId = streamId; this.payload = payload;
    }
  }

  private static void printStats(String prefix) {
    System.out.printf("%s connections=%d client_bytes=%d client_frames=%d server_frames=%d "
            + "service_calls=%d target_parser_calls=%d socket_errors=%d%n",
        prefix, connections.get(), clientBytes.get(), clientFrames.get(), serverFrames.get(),
        serviceCalls.get(), targetParserCalls.get(), socketErrors.get());
  }

  public static void main(String[] args) throws Exception {
    if (args.length != 1) throw new IllegalArgumentException("usage: CORPUS_DIRECTORY");
    try (var files = Files.list(Path.of(args[0]))) {
      List<Path> corpus = files.filter(Files::isRegularFile)
          .sorted(Comparator.naturalOrder()).collect(Collectors.toList());
      for (Path path : corpus) {
        fuzzerTestOneInput(Files.readAllBytes(path));
      }
    }
    printStats("DIRECT_TCP_HTTP2_CORPUS");
    server.shutdownNow();
    if (socketErrors.get() != 0 || targetParserCalls.get() != connections.get()) {
      throw new IllegalStateException("direct HTTP/2 corpus did not reach the target parser for every case");
    }
  }
}
