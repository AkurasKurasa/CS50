#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    char key[27]; 

    if (argc == 2) {
        strncpy(key, argv[1], 26);
        key[26] = '\0';
    } else {
        printf("Enter 26-character key: ");
        if (scanf("%26s", key) != 1) {
            printf("Error reading key.\n");
            return 1;
        }
    }

    if (strlen(key) != 26) {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    int seen[26] = {0};
    for (int i = 0; i < 26; i++) {
        if (!isalpha((unsigned char)key[i])) {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }
        int idx = toupper((unsigned char)key[i]) - 'A';
        if (seen[idx]) {
            printf("Key must not contain repeated characters.\n");
            return 1;
        }
        seen[idx] = 1;
    }

    char plaintext[1024];
    printf("plaintext:  ");
    getchar(); 
    if (fgets(plaintext, sizeof(plaintext), stdin) == NULL) {
        printf("Error reading plaintext.\n");
        return 1;
    }

    size_t plen = strlen(plaintext);
    if (plen > 0 && plaintext[plen - 1] == '\n') {
        plaintext[plen - 1] = '\0';
    }

    printf("ciphertext: ");
    for (int i = 0; plaintext[i] != '\0'; i++) {
        char c = plaintext[i];
        if (isupper((unsigned char)c)) {
            int alphaIndex = c - 'A';
            printf("%c", toupper((unsigned char)key[alphaIndex]));
        } else if (islower((unsigned char)c)) {
            int alphaIndex = c - 'a';
            printf("%c", tolower((unsigned char)key[alphaIndex]));
        } else {
            printf("%c", c);
        }
    }
    printf("\n");

    return 0;
}
