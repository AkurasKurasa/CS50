#include <stdio.h>
#include <ctype.h>
#include <string.h>

void get_stats(char *text, int *letters, int *words, int *sentences) {
    int letterCount = 0;
    int wordCount = 0;
    int sentenceCount = 0;
    int inWord = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        if (isalpha((unsigned char)c)) {
            letterCount++;
        }

        if (c == '.' || c == '!' || c == '?') {
            sentenceCount++;
        }

        if (!isspace((unsigned char)c)) {
            if (!inWord) {
                wordCount++;
                inWord = 1;
            }
        } else {
            inWord = 0;
        }
    }

    *letters = letterCount;
    *words = wordCount;
    *sentences = sentenceCount;
}

// Function to calculate Coleman-Liau index
double colemanLiauIndex(double L, double S) {
    return 0.0588 * L - 0.296 * S - 15.8;
}

int main(void)
{
    char text[2000];

    printf("Text: ");
    fgets(text, sizeof(text), stdin);

    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    int letterCount, wordCount, sentenceCount;
    get_stats(text, &letterCount, &wordCount, &sentenceCount);

    double L = ((double)letterCount / wordCount) * 100.0;
    double S = ((double)sentenceCount / wordCount) * 100.0;

    double index = colemanLiauIndex(L, S);
    int roundedIndex = (int)(index + 0.5); // round to nearest integer

    if (roundedIndex < 1) {
        printf("Before Grade 1\n");
    } else if (roundedIndex >= 16) {
        printf("Grade 16+\n");
    } else {
        printf("Grade %d\n", roundedIndex);
    }

    return 0;
}
