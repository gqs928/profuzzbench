package benchmark;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.stream.Stream;

/** Deterministic one-process replay used before and after a Jazzer campaign. */
public final class ReplayMain {
    private ReplayMain() {}

    public static void main(String[] args) throws IOException {
        if (args.length != 1) throw new IllegalArgumentException("usage: ReplayMain <corpus-dir>");
        Path corpus = Path.of(args[0]);
        List<Path> files;
        try (Stream<Path> stream = Files.list(corpus)) {
            files = stream.filter(Files::isRegularFile)
                    .filter(path -> !path.getFileName().toString().startsWith("."))
                    .filter(path -> !path.getFileName().toString().equals("README.md"))
                    .filter(path -> !path.getFileName().toString().equals("SHA256SUMS"))
                    .sorted(Comparator.comparing(path -> path.getFileName().toString()))
                    .toList();
        }
        List<String> failures = new ArrayList<>();
        for (Path file : files) {
            try {
                CoapUdpFuzzTarget.fuzzerTestOneInput(Files.readAllBytes(file));
            } catch (Throwable unexpected) {
                failures.add(file.getFileName() + ": " + unexpected.getClass().getName() + ": " + unexpected.getMessage());
            }
        }
        System.out.println("input_count=" + files.size());
        System.out.println("known_empty_message_rejection_count="
                + CoapUdpFuzzTarget.knownEmptyMessageRejectionCount());
        System.out.println("known_block_payload_rejection_count="
                + CoapUdpFuzzTarget.knownBlockPayloadRejectionCount());
        System.out.println("failure_count=" + failures.size());
        for (String failure : failures) System.out.println("failure=" + failure);
        if (!failures.isEmpty()) System.exit(1);
    }
}
