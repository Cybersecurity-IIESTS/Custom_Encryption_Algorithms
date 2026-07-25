#include <stdio.h>
#include <string.h>

#define ROUNDS 3

static unsigned char sbox[256];
static unsigned char isbox[256];

unsigned char rotl8(unsigned char x, int r) { return (x << r) | (x >> (8 - r)); }
unsigned char rotr8(unsigned char x, int r) { return (x >> r) | (x << (8 - r)); }

unsigned int fnv1a(const char *s) {
    unsigned int h = 0x811c9dc5;
    while (*s) { h ^= (unsigned char)*s++; h *= 0x01000193; }
    return h;
}

void init_sbox(unsigned int seed) {
    for (int i = 0; i < 256; i++) sbox[i] = i;
    unsigned int j = 0;
    for (int i = 0; i < 256; i++) {
        j = (j + sbox[i] + ((seed >> ((i & 3) * 8)) & 0xFF)) % 256;
        unsigned char t = sbox[i]; sbox[i] = sbox[j]; sbox[j] = t;
    }
    for (int i = 0; i < 256; i++) isbox[sbox[i]] = i;
}

unsigned char kstream(unsigned int seed, int pos) {
    unsigned int x = seed ^ (unsigned int)(pos * 0x9e3779b9);
    x ^= x >> 16; x *= 0x45d9f3b; x ^= x >> 16;
    return (unsigned char)(x & 0xFF);
}

void encrypt(unsigned char *buf, int n, const char *key) {
    unsigned int base = fnv1a(key);
    for (int r = 0; r < ROUNDS; r++) {
        unsigned int ks = base ^ (unsigned int)(r * 0x9e3779b9);
        init_sbox(ks);
        unsigned char chain = kstream(ks, 0xFF);
        for (int i = 0; i < n; i++) {
            unsigned char k = kstream(ks, i);
            buf[i] ^= k;
            buf[i]  = sbox[buf[i]];
            buf[i]  = rotl8(buf[i], (i % 7) + 1);
            unsigned char nc = buf[i] ^ rotl8(k, 5);
            buf[i] ^= chain;
            chain   = nc;
        }
        for (int i = 0, j = n - 1; i < j; i++, j--) {
            unsigned char t = buf[i]; buf[i] = buf[j]; buf[j] = t;
        }
    }
}

void decrypt(unsigned char *buf, int n, const char *key) {
    unsigned int base = fnv1a(key);
    for (int r = ROUNDS - 1; r >= 0; r--) {
        unsigned int ks = base ^ (unsigned int)(r * 0x9e3779b9);
        init_sbox(ks);
        for (int i = 0, j = n - 1; i < j; i++, j--) {
            unsigned char t = buf[i]; buf[i] = buf[j]; buf[j] = t;
        }
        unsigned char chain = kstream(ks, 0xFF);
        for (int i = 0; i < n; i++) {
            unsigned char k = kstream(ks, i);
            buf[i] ^= chain;
            unsigned char nc = buf[i] ^ rotl8(k, 5);
            buf[i]  = rotr8(buf[i], (i % 7) + 1);
            buf[i]  = isbox[buf[i]];
            buf[i] ^= k;
            chain   = nc;
        }
    }
}

void print_hex(const unsigned char *buf, int n) {
    for (int i = 0; i < n; i++) printf("%02x ", buf[i]);
    printf("\n");
}