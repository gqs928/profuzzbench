import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

public class Crash_6f6a0b8203d6c550caebbf83f4349c08de78ffcd {
    static final String base64Bytes = String.join("", "aA0AAAAAZgEFAAEAAQAA");

    public static void main(String[] args) throws Throwable {
        Crash_6f6a0b8203d6c550caebbf83f4349c08de78ffcd.class.getClassLoader().setDefaultAssertionStatus(true);
        try {
            Method fuzzerInitialize = org.openmuc.j60870.J60870Fuzzer.class.getMethod("fuzzerInitialize");
            fuzzerInitialize.invoke(null);
        } catch (NoSuchMethodException ignored) {
            try {
                Method fuzzerInitialize = org.openmuc.j60870.J60870Fuzzer.class.getMethod("fuzzerInitialize", String[].class);
                fuzzerInitialize.invoke(null, (Object) args);
            } catch (NoSuchMethodException ignored1) {
            } catch (IllegalAccessException | InvocationTargetException e) {
                e.printStackTrace();
                System.exit(1);
            }
        } catch (IllegalAccessException | InvocationTargetException e) {
            e.printStackTrace();
            System.exit(1);
        }
        byte[] input = java.util.Base64.getDecoder().decode(base64Bytes);
        org.openmuc.j60870.J60870Fuzzer.fuzzerTestOneInput(input);
    }
}