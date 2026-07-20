#include <stdio.h>
#include <string.h>

int main() {

    int states, symbols;
    int transition[10][10];
    char output[10][10];
    char alphabet[10];
    char input[100];
    char result[100];

    int start;

    printf("Enter number of states: ");
    scanf("%d", &states);

    printf("Enter number of input symbols: ");
    scanf("%d", &symbols);

    printf("Enter input symbols: ");
    for(int i=0;i<symbols;i++)
        scanf(" %c",&alphabet[i]);

    printf("Enter start state: ");
    scanf("%d",&start);

    printf("\nEnter Transition and Output Table:\n");

    for(int i=0;i<states;i++)
    {
        for(int j=0;j<symbols;j++)
        {
            printf("δ(q%d,%c)=q",i,alphabet[j]);
            scanf("%d",&transition[i][j]);

            printf("λ(q%d,%c)=",i,alphabet[j]);
            scanf(" %c",&output[i][j]);
        }
    }

    printf("\nEnter input string: ");
    scanf("%s",input);

    int curr=start;

    printf("\nSteps:\n");

    for(int i=0;input[i]!='\0';i++)
    {
        int index=-1;

        for(int j=0;j<symbols;j++)
        {
            if(input[i]==alphabet[j])
            {
                index=j;
                break;
            }
        }

        if(index==-1)
        {
            printf("Invalid Symbol\n");
            return 0;
        }

        printf("δ(q%d,%c)=q%d   λ=%c\n",
                curr,
                input[i],
                transition[curr][index],
                output[curr][index]);

        result[i]=output[curr][index];

        curr=transition[curr][index];
    }

    result[strlen(input)]='\0';

    printf("\nOutput String : %s\n",result);
    printf("Final State   : q%d\n",curr);

    return 0;
}