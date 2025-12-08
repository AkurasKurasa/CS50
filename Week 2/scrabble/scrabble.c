#include <stdio.h>
#include <ctype.h>
#include <string.h>

void clean_for_scrabble(char *src, char *dst) {
    int j = 0;
    for (int i = 0; src[i] != '\0'; i++) {
        if (isalpha((unsigned char) src[i])) {
            dst[j++] = toupper(src[i]);
        }
    }
    dst[j] = '\0';
}

int compute_score(char *word, int scores[]) {
    int total = 0;

    for (int i = 0; word[i] != '\0'; i++) {
        char c = word[i];
        total += scores[c - 'A'];
    }

    return total;
}

int main(void) {
    char p_one_raw[50], p_two_raw[50];
    char p_one[50], p_two[50];

    int scores[26] = {
        1, 3, 3, 2, 1, 4, 2, 4, 1, 8,
        5, 1, 3, 1, 1, 3, 10, 1, 1, 1,
        1, 4, 4, 8, 4, 10
    };

    printf("Player 1: ");
    scanf("%49s", p_one_raw);

    printf("Player 2: ");
    scanf("%49s", p_two_raw);

    clean_for_scrabble(p_one_raw, p_one);
    clean_for_scrabble(p_two_raw, p_two);

    int score1 = compute_score(p_one, scores);
    int score2 = compute_score(p_two, scores);

    if (score1 > score2) {
        printf("Player 1 wins!\n");
    } else if (score2 > score1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}
