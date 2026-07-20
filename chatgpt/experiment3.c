#include <stdio.h>
#include <string.h>

int main() {

    int states, symbols, finalCount;
    int trans[10][10][10];
    int count[10][10];
    int final[10];
    char input[100];

    printf("Enter total number of states (e.g., 3): ");
    scanf("%d",&states);

    printf("Enter total number of input symbols (e.g., 2 for 'a' and 'b'): ");
    scanf("%d",&symbols);

    printf("\nEnter transitions:\n");

    for(int i=0;i<states;i++)
    {
        for(int j=0;j<symbols;j++)
        {
            printf("How many next states does q%d go to on '%c'? ", i, 'a'+j);
            scanf("%d",&count[i][j]);

            if (count[i][j] > 0) {
                printf("Enter the %d next state(s) (space-separated, e.g., 0 1): ", count[i][j]);
                for(int k=0;k<count[i][j];k++) {
                    scanf("%d",&trans[i][j][k]);
                }
            }
        }
    }

    printf("\nEnter number of final (accepting) states: ");
    scanf("%d",&finalCount);

    if (finalCount > 0) {
        printf("Enter the final state(s) (space-separated, e.g., 2): ");
        for(int i=0;i<finalCount;i++) {
            scanf("%d",&final[i]);
        }
    }

    printf("\nEnter input string to test (e.g., ab): ");
    scanf("%s",input);

    int current[10]={0};
    int next[10];
    int invalid=0;

    current[0]=1;      // q0 is start state

    printf("\nSteps:\n");
 printf("δ*(q0, %s)\n",input);

    for(int i=0;input[i]!='\0';i++)
    {
        printf("\nReading %c\n",input[i]);

        for(int j=0;j<states;j++)
            next[j]=0;

        int s=input[i]-'a';

        if(s<0 || s>=symbols)
        {
            invalid=1;
            break;
        }

        for(int state=0;state<states;state++)
        {
            if(current[state])
            {
                printf("\tδ(q%d,%c) -> ",state,input[i]);

                for(int k=0;k<count[state][s];k++)
                {
                    int ns=trans[state][s][k];

                    printf("q%d ",ns);

                    next[ns]=1;
                }

                printf("\n");
            }
        }

        for(int j=0;j<states;j++)
            current[j]=next[j];
    }

    int accept=0;

    if(!invalid)
    {
        for(int i=0;i<finalCount;i++)
        {
            if(current[final[i]])
            {
                accept=1;
                break;
            }
        }
    }

    if(invalid)
        printf("\nRejected (Invalid Symbol)\n");
    else if(accept)
        printf("\nAccepted\n");
    else
        printf("\nRejected\n");

    return 0;
}