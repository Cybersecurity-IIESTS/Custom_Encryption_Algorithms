#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void encrypt(unsigned char *buf, int n, const char *key);
void decrypt(unsigned char *buf, int n, const char *key);
void print_hex(const unsigned char *buf, int n);

typedef struct { const char *text; const char *key; } TestCase;

int main() {

    TestCase tests[] = {
        { "nevergonnagiveyouup",   "secretkey"  },
        { "nevergonnaletyoudown",  "secretkey"  },
        { "rickastley",            "mypassword" },
        { "rickrolls",             "mypassword" },
        { "hello world",           "abc123"     },
    };

    int count = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < count; i++) {

        int n = strlen(tests[i].text);
        unsigned char *buf = malloc(n);
        memcpy(buf, tests[i].text, n);

        printf("Plain  : %s\n", tests[i].text);
        printf("Key    : %s\n", tests[i].key);

        encrypt(buf, n, tests[i].key);
        printf("Cipher : ");
        print_hex(buf, n);

        decrypt(buf, n, tests[i].key);
        printf("Decrypted : %.*s\n", n, (char *)buf);

        int ok = memcmp(buf, tests[i].text, n) == 0;
        printf("Round-trip: %s\n\n", ok ? "PASS" : "FAIL");

        free(buf);
    }

    return 0;
}