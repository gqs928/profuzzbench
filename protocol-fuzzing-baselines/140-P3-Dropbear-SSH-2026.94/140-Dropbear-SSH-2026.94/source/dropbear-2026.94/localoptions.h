/* Keep the build usable without libcrypt; this direct service check stops
 * after the SSH pre-authentication/key-exchange path. */
#define DROPBEAR_SVR_PASSWORD_AUTH 0
