#ifndef USER_SETTINGS_H
#define USER_SETTINGS_H

/* Włączamy jawnie flagę dla środowisk wbudowanych */
//#define WOLFSSL_USER_SETTINGS
/* W user_settings.h */
#include <stdint.h>

#define WOLFCRYPT_ONLY
#define NO_FILESYSTEM
#define NO_WOLFSSL_DIR
#define NO_MAIN_DRIVER
#define WOLFSSL_NO_FILESYSTEM
/* Optionally define for embedded environment */
#define WOLFSSL_EMBEDDED

#define SINGLE_THREADED
#define WOLFSSL_USER_IO
#define NO_WRITEV
#define NO_SYS_TIME_H

#define WOLFSSL_SHA256
#define HAV


#define WC_AES_TIMING_RESISTANTE_AESGCM

/* Wyłączamy systemowy generator */
#define NO_DEV_RANDOM


/* Jeśli kompilator krzyczy też o seed (generator ziarna) */
#define CUSTOM_RAND_TYPE unsigned int


#ifdef __cplusplus
extern "C" {
#endif
    /* Informujemy kompilator, że taka funkcja istnieje w projekcie */
    uint32_t get_rand_32(void);
#ifdef __cplusplus
}
#endif

/* Informujemy wolfSSL, że sami dostarczymy funkcję generującą losowe bajty */
#define CUSTOM_RAND_GENERATE get_rand_32
#endif /* USER_SETTINGS_H */
