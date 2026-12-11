import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

public class Crash_27d5482eebd075de44389774fce28c69f45c8a75 {
    static final String base64Bytes = String.join("", "aA==");

    public static void main(String[] args) throws Throwable {
        Crash_27d5482eebd075de44389774fce28c69f45c8a75.class.getClassLoader().setDefaultAssertionStatus(true);
        try {
            Method fuzzerInitialize = org.openmuc.j60870.NetworkJ60870Fuzzer.class.getMethod("fuzzerInitialize");
            fuzzerInitialize.invoke(null);
        } catch (NoSuchMethodException ignored) {
            try {
                Method fuzzerInitialize = org.openmuc.j60870.NetworkJ60870Fuzzer.class.getMethod("fuzzerInitialize", String[].class);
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
        org.openmuc.j60870.NetworkJ60870Fuzzer.fuzzerTestOneInput(input);
    }
}