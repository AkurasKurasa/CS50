#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to count letters, words, and sentences
void get_stats(char *text, int *letters, int *words, int *sentences) {
    int letterCount = 0;
    int wordCount = 0;
    int sentenceCount = 0;
    int inWord = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        // Count letters
        if (isalpha((unsigned char)c)) {
            letterCount++;
        }

        // Count sentences
        if (c == '.' || c == '!' || c == '?') {
            sentenceCount++;
        }

        // Count words using CS50 inWord logic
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

    // Remove trailing newline if present
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }

    int letterCount, wordCount, sentenceCount;
    get_stats(text, &letterCount, &wordCount, &sentenceCount);

    // Compute L and S per 100 words
    double L = ((double)letterCount / wordCount) * 100.0;
    double S = ((double)sentenceCount / wordCount) * 100.0;

    double index = colemanLiauIndex(L, S);
    int roundedIndex = (int)(index + 0.5); // round to nearest integer

    // Print grade level
    if (roundedIndex < 1) {
        printf("Before Grade 1\n");
    } else if (roundedIndex >= 16) {
        printf("Grade 16+\n");
    } else {
        printf("Grade %d\n", roundedIndex);
    }

    return 0;
}
