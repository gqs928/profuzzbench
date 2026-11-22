import java.io.InputStream;
import java.io.OutputStream;
import java.net.URL;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.nio.file.StandardCopyOption;

/** Minimal HTTPS downloader using only the JDK, for reproducible container builds. */
public final class HttpGet {
    private HttpGet() {}

    public static void main(String[] args) throws Exception {
        if (args.length != 2) {
            throw new IllegalArgumentException("usage: HttpGet URL OUTPUT");
        }
        Path output = Paths.get(args[1]);
        Path temporary = output.resolveSibling(output.getFileName() + ".part");
        try (InputStream input = new URL(args[0]).openStream();
             OutputStream stream = Files.newOutputStream(temporary)) {
            input.transferTo(stream);
        }
        Files.move(temporary, output, StandardCopyOption.REPLACE_EXISTING);
    }
}
