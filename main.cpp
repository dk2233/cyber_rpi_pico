#include <wolfssl/wolfcrypt/settings.h>
#include <wolfssl/wolfcrypt/hmac.h>
#include <wolfssl/wolfcrypt/types.h>
#include <pico/rand.h>


int main()
{

// Inicjalizacja samego silnika krypto (jeśli potrzebna, np. dla RNG)

    int result = wolfCrypt_Init();

    while(1){};


    return 0;
}
