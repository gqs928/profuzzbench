import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

public class Crash_77ada6d6b00ac4845b9502e9fb7dd1213df3b751 {
    static final String base64Bytes = String.join("", "gQsADAEkgQsACwAh");

    public static void main(String[] args) throws Throwable {
        Crash_77ada6d6b00ac4845b9502e9fb7dd1213df3b751.class.getClassLoader().setDefaultAssertionStatus(true);
        try {
            Method fuzzerInitialize = com.serotonin.bacnet4j.npdu.ip.BACnet4JFuzzer.class.getMethod("fuzzerInitialize");
            fuzzerInitialize.invoke(null);
        } catch (NoSuchMethodException ignored) {
            try {
                Method fuzzerInitialize = com.serotonin.bacnet4j.npdu.ip.BACnet4JFuzzer.class.getMethod("fuzzerInitialize", String[].class);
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
        com.serotonin.bacnet4j.npdu.ip.BACnet4JFuzzer.fuzzerTestOneInput(input);
    }
}