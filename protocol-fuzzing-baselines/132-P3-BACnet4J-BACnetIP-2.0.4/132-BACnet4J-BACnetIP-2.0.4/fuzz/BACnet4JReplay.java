package com.serotonin.bacnet4j.npdu.ip;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.Comparator;
import java.util.stream.Stream;

public final class BACnet4JReplay {
    private BACnet4JReplay() {
    }

    public static void main(String[] args) throws IOException {
        if (args.length != 1) {
            throw new IllegalArgumentException("usage: BACnet4JReplay <corpus-directory>");
        }

        Path corpus = Paths.get(args[0]);
        long[] processed = {0};
        try (Stream<Path> files = Files.list(corpus)) {
            files.filter(Files::isRegularFile).sorted(Comparator.comparing(Path::toString)).forEach(path -> {
                try {
                    BACnet4JFuzzer.fuzzerTestOneInput(Files.readAllBytes(path));
                    processed[0]++;
                } catch (IOException error) {
                    throw new ReplayFailure(path, error);
                }
            });
        } catch (ReplayFailure failure) {
            throw new IOException("Failed replaying " + failure.path, failure.getCause());
        }
        System.out.println("Replayed " + processed[0] + " corpus files successfully");
    }

    private static final class ReplayFailure extends RuntimeException {
        private static final long serialVersionUID = 1L;
        private final Path path;

        ReplayFailure(Path path, IOException cause) {
            super(cause);
            this.path = path;
        }
    }
}
