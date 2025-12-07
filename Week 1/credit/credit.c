#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char creditCard[256];
    char cleanCard[256];
    int validInput;

    do {
        printf("Number: ");
        if (!fgets(creditCard, sizeof(creditCard), stdin)) continue;

        creditCard[strcspn(creditCard, "\n")] = 0;

        validInput = 1;  
        int digitCount = 0;

        for (int i = 0; i < strlen(creditCard); i++) {
            if (!isdigit(creditCard[i])) { 
                validInput = 0; 
                break;
            } else {
                digitCount++;
            }
        }

        if (digitCount == 0) {  // empty input
            validInput = 0;
        }

    } while (!validInput);

    strcpy(cleanCard, creditCard);

    int length = strlen(cleanCard);
    int mult = 0;
    int notMult = 0;

    for (int i = length - 1, pos = 0; i >= 0; i--, pos++) {
        int digit = cleanCard[i] - '0';
        if (pos % 2 == 1) {
            int num = digit * 2;
            int res = 0;
            while (num > 0) {
                res += num % 10;
                num /= 10;
            }
            mult += res;
        } else {
            notMult += digit;
        }
    }

    int sum = mult + notMult;

    if (sum % 10 == 0) {

        int firstDigit = cleanCard[0] - '0';
        int firstTwo = (cleanCard[0]-'0')*10 + (cleanCard[1]-'0');
        int firstFour = (cleanCard[0]-'0')*1000 + (cleanCard[1]-'0')*100 + (cleanCard[2]-'0')*10 + (cleanCard[3]-'0');

        if (firstDigit == 4 && (length == 13 || length == 16 || length == 19)) {
            printf("VISA\n");
        } 
        else if ((firstTwo >= 51 && firstTwo <= 55 || (firstFour >= 2221 && firstFour <= 2720)) && length == 16) {
            printf("MasterCard\n");
        }
        else if ((firstTwo == 34 || firstTwo == 37) && length == 15) {
            printf("AMEX\n");
        }
        else {
            printf("Unknown\n");
        }

    } else {
        printf("INVALID\n");
    }

    return 0;
}
