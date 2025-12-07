#include <stdio.h>

void printRow(char c, int row, int height) {
    for (int i = 0; i < height - row; i++) {
        printf(" ");
    }

    for (int i = 0; i < row; i++) {
        printf("%c", c);
    }

    printf("  ");

    for (int i = 0; i < row; i++) {
        printf("%c", c);
    }
}

int main() {
    int num;

    do {
        printf("Height: ");
        scanf("%d", &num);
    } while (num < 1 || num > 8);

    for (int i = 1; i <= num; i++) {
        printRow('#', i, num); 
        printf("\n");     
    }

    return 0;
}
