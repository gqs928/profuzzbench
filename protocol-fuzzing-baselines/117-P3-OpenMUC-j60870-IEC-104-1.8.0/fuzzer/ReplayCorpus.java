package org.openmuc.j60870;

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Comparator;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.stream.Stream;
import java.util.stream.Collectors;

/** Deterministic, uninstrumented replay of each corpus file in a fresh parser invocation. */
public final class ReplayCorpus {
    private ReplayCorpus() {}

    public static void main(String[] args) throws Exception {
        Path corpus = Path.of(args[0]);
        AtomicInteger files = new AtomicInteger();
        Map<String, Integer> runtimeExceptions = new LinkedHashMap<>();
        try (Stream<Path> paths = Files.list(corpus)) {
            List<Path> entries = paths.filter(Files::isRegularFile)
                    .sorted(Comparator.comparing(Path::toString)).collect(Collectors.toList());
            for (Path path : entries) {
                byte[] input = Files.readAllBytes(path);
                try {
                    J60870Fuzzer.fuzzerTestOneInput(input);
                    System.out.println(path.getFileName() + "\t" + input.length + "\tREPLAYED");
                }
                catch (RuntimeException exception) {
                    String key = exception.getClass().getName() + ": " + exception.getMessage();
                    runtimeExceptions.merge(key, 1, Integer::sum);
                    System.out.println(path.getFileName() + "\t" + input.length + "\tRUNTIME_EXCEPTION\t" + key);
                }
                files.incrementAndGet();
            }
        }
        System.out.println("replayed=" + files.get());
        for (Map.Entry<String, Integer> entry : runtimeExceptions.entrySet()) {
            System.out.println("runtime_exception_count=" + entry.getValue() + "\t" + entry.getKey());
        }
    }
}
