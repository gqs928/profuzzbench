package io.grpc;

import java.nio.file.Files;
import java.nio.file.Path;

public final class GrpcJavaMetadataReplay {
  private GrpcJavaMetadataReplay() {}

  public static void main(String[] args) throws Exception {
    if (args.length == 0) {
      throw new IllegalArgumentException("usage: GrpcJavaMetadataReplay SEED_FILE...");
    }
    int accepted = 0;
    int rejected = 0;
    for (String arg : args) {
      byte[] input = Files.readAllBytes(Path.of(arg));
      boolean ok = GrpcJavaMetadataFuzzer.parseOne(input);
      if (ok) accepted++;
      else rejected++;
      System.out.printf("%s\t%d\t%s%n", arg, input.length, ok ? "ACCEPT" : "REJECT");
    }
    System.out.printf("SUMMARY accepted=%d rejected=%d infrastructure_errors=0%n",
        accepted, rejected);
  }
}
