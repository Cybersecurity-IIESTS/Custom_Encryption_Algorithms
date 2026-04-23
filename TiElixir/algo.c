#include <stdio.h>
#include <string.h>

#define P 1000003
#define M 1000033

unsigned char rotl8(unsigned char x, int r) {
    return (x << r) | (x >> (8 - r));
}

void mirror_xor_obfuscate(const char *s) {

    int n = strlen(s);
    int prev = 0;

    for(int i = 0; i < n; i++) {

        unsigned char front = s[i];
        unsigned char back  = s[n - i - 1];

        unsigned int x = front ^ back;

        // bit rotation
        x = rotl8(x, 3);

        // prime mixing
        x = (x * P + i * 97) % M;

        // chaining
        x = x ^ prev;
        prev = x % 256;

        printf("%u ", x);
    }

    printf("\n");
}