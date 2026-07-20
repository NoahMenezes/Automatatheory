#include <stdio.h>
#include <string.h>

int main() {
    int states, symbols, finalCount;
    int table[10][10], final[10];
    char input[100];

    printf("Enter number of states: ");
    scanf("%d", &states);

    printf("Enter number of symbols: ");
    scanf("%d", &symbols);

    printf("\nEnter transitions:\n");
    for (int i = 0; i < states; i++) {
        for (int j = 0; j < symbols; j++) {
            printf("State q%d on '%c' -> q", i, 'a' + j);
            scanf("%d", &table[i][j]);
        }
    }

    printf("\nEnter number of final states: ");
    scanf("%d", &finalCount);

    printf("Enter final states: ");
    for (int i = 0; i < finalCount; i++)
        scanf("%d", &final[i]);

    printf("\nEnter string: ");
    scanf("%s", input);

    int curr = 0;
    int invalid = 0;

    printf("\nSteps:\n");
    printf("δ*(q0, %s)\n", input);

    for (int i = 0; input[i] != '\0'; i++) {

        printf("\t= δ(q%d, %c)\n", curr, input[i]);

        int s = input[i] - 'a';

        if (s < 0 || s >= symbols) {
            invalid = 1;
            break;
        }

        curr = table[curr][s];
    }

    int accept = 0;

    if (!invalid) {
        for (int i = 0; i < finalCount; i++) {
            if (curr == final[i]) {
                accept = 1;
                break;
            }
        }
    }

    if (invalid)
        printf("\nRejected (Invalid Symbol)\n");
    else if (accept)
        printf("\nAccepted\n");
    else
        printf("\nRejected\n");

    return 0;
}