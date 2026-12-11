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
        long[] slow = {0};
        long[] incomplete = {0};
        try (Stream<Path> files = Files.list(corpus)) {
            files.filter(Files::isRegularFile).sorted(Comparator.comparing(Path::toString)).forEach(path -> {
                try {
                    long startedBefore = BACnet4JDirectMetrics.parserStarted.get();
                    long completedBefore = BACnet4JDirectMetrics.parserCompleted.get();
                    long inputStartedAt = System.nanoTime();
                    BACnet4JFuzzer.fuzzerTestOneInput(Files.readAllBytes(path));
                    processed[0]++;
                    // BACnet4J waits up to four segment timeouts (20s by default) for a missing segment.
                    long deadline = inputStartedAt + java.util.concurrent.TimeUnit.SECONDS.toNanos(25);
                    while ((BACnet4JDirectMetrics.parserStarted.get() <= startedBefore ||
                            BACnet4JDirectMetrics.parserCompleted.get() <= completedBefore) &&
                            System.nanoTime() < deadline) {
                        try {
                            Thread.sleep(1);
                        } catch (InterruptedException interrupted) {
                            Thread.currentThread().interrupt();
                            throw new RuntimeException(interrupted);
                        }
                    }
                    long elapsedMs = java.util.concurrent.TimeUnit.NANOSECONDS.toMillis(
                            System.nanoTime() - inputStartedAt);
                    if (elapsedMs > 1000) {
                        slow[0]++;
                        System.err.println("REPLAY_INPUT_OVER_1S path=" + path + " elapsed_ms=" + elapsedMs);
                    }
                    if (BACnet4JDirectMetrics.parserStarted.get() <= startedBefore ||
                            BACnet4JDirectMetrics.parserCompleted.get() <= completedBefore) {
                        incomplete[0]++;
                        System.err.println("REPLAY_INPUT_INCOMPLETE path=" + path);
                    }
                } catch (IOException error) {
                    throw new ReplayFailure(path, error);
                }
            });
        } catch (ReplayFailure failure) {
            throw new IOException("Failed replaying " + failure.path, failure.getCause());
        }
        System.out.println("Replayed " + processed[0] + " corpus files; >1s target completions=" + slow[0]
                + "; still incomplete after the 25s BACnet segment wait allowance=" + incomplete[0]);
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
