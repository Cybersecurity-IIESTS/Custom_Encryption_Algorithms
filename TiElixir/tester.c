#include <stdio.h>

void mirror_xor_obfuscate(const char *s);

int main() {

    char *tests[] = {
    "nevergonnagiveyouup",
    "nevergonnaletyoudown",
    "rickastley",
    "rickrolls"
    };

    int count = sizeof(tests) / sizeof(tests[0]);

    for(int i = 0; i < count; i++) {
        printf("Input: %s\nOutput: ", tests[i]);
        mirror_xor_obfuscate(tests[i]);
        printf("\n");
    }

    return 0;
}