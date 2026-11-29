/*
 * Directly fuzz gRPC-Java's HTTP/2 metadata and trailer parsers from the
 * official 1.85.1 API/core artifacts. This does not claim to fuzz Netty's
 * HTTP/2 frame decoder or a complete RPC server handshake.
 */
package io.grpc;

import io.grpc.internal.GrpcUtil;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;

public final class GrpcJavaMetadataFuzzer {
  private static final byte[] TIMEOUT_NAME = "grpc-timeout".getBytes(StandardCharsets.US_ASCII);
  private static final byte[] STATUS_NAME = "grpc-status".getBytes(StandardCharsets.US_ASCII);
  private static final byte[] MESSAGE_NAME = "grpc-message".getBytes(StandardCharsets.US_ASCII);

  private GrpcJavaMetadataFuzzer() {}

  public static void fuzzerTestOneInput(byte[] input) {
    parseOne(input);
  }

  static boolean parseOne(byte[] input) {
    int separator = -1;
    for (int i = 0; i < input.length; i++) {
      if (input[i] == 0) {
        separator = i;
        break;
      }
    }
    byte[] name = separator < 0 ? input : Arrays.copyOfRange(input, 0, separator);
    byte[] value = separator < 0 ? new byte[0]
        : Arrays.copyOfRange(input, separator + 1, input.length);
    Metadata metadata = InternalMetadata.newMetadata(1, name, value);
    try {
      if (Arrays.equals(name, TIMEOUT_NAME)) {
        metadata.get(GrpcUtil.TIMEOUT_KEY);
      } else if (Arrays.equals(name, STATUS_NAME)) {
        metadata.get(Status.CODE_KEY);
      } else if (Arrays.equals(name, MESSAGE_NAME)) {
        metadata.get(Status.MESSAGE_KEY);
      } else if (endsWith(name, Metadata.BINARY_HEADER_SUFFIX)) {
        Metadata.Key<byte[]> key = Metadata.Key.of(
            new String(name, StandardCharsets.US_ASCII), Metadata.BINARY_BYTE_MARSHALLER);
        metadata.get(key);
      } else {
        Metadata.Key<String> key = Metadata.Key.of(
            new String(name, StandardCharsets.US_ASCII), Metadata.ASCII_STRING_MARSHALLER);
        metadata.get(key);
      }
      InternalMetadata.serialize(metadata);
      metadata.toString();
      return true;
    } catch (IllegalArgumentException expectedMalformedMetadata) {
      return false;
    }
  }

  private static boolean endsWith(byte[] value, String suffix) {
    byte[] ending = suffix.getBytes(StandardCharsets.US_ASCII);
    if (value.length < ending.length) return false;
    for (int i = 0; i < ending.length; i++) {
      if (value[value.length - ending.length + i] != ending[i]) return false;
    }
    return true;
  }
}
