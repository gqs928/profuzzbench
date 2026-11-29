import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

public class Crash_eb7b39a576ab2c5f336a1bcd01a85dac1df35e29 {
    static final String base64Bytes = String.join("", "MDxycGMtcmVwbHkgeG1sbnM9InVybjppZXRmOnBhcmFtczp4bWw6bnM6bmV0Y29uZjpiYXNlOjEuMCIgbWVzc2FnZS1pZD0iMSI+PG9rLz48L3JwYy1yZXBseT5dXT5dXT4=");

    public static void main(String[] args) throws Throwable {
        Crash_eb7b39a576ab2c5f336a1bcd01a85dac1df35e29.class.getClassLoader().setDefaultAssertionStatus(true);
        try {
            Method fuzzerInitialize = NetconfCodecFuzzer.class.getMethod("fuzzerInitialize");
            fuzzerInitialize.invoke(null);
        } catch (NoSuchMethodException ignored) {
            try {
                Method fuzzerInitialize = NetconfCodecFuzzer.class.getMethod("fuzzerInitialize", String[].class);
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
        NetconfCodecFuzzer.fuzzerTestOneInput(input);
    }
}