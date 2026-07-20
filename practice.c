#include<stdio.h>
#include<string.h>

#define MAX 20
typedef struct{
    int from;
    char input;
    char stackSymbol;
    int to;
    char push[10];
}Transition;
Transition t[MAX];

int main(){
    int states, transistions;
    int startState;
    int finalState;
    printf("enter the transitions: ");
    scanf("%d", &transistions);
    printf("Enter the startState: ");
    scanf("%d", &startState);
    printf("Enter the finalState: ");
    scanf("%d", &finalState);
    for(int i=0;i<transistions;i++){
        scanf("%d %c %c %d %s", &t[i].from, &t[i].input, &t[i].stackSymbol, &t[i].to, &t[i].push);
    }
    char str[MAX];
    printf("enter the str: ");
    scanf("%s", &str);
    char stack[100];
    int pos=0;
    int top=0;
    int currentState=startState;
    stack[top]='Z';
    while(str[pos]!='\0'){
        char input=str[pos];
        char stk=stack[top];
        int found=0;
        for(int i=0;i<transistions;i++){
            if(t[i].from==currentState && t[i].input==input && t[i].stackSymbol==stk){
                top--;
                if(strcmp(t[i].push, "$")!=0){
                    int len=strlen(t[i].push);
                    for(int j=len-1;j>=0;j--){
                        stack[++top]=t[i].push[j];
                    }
                }
                currentState=t[i].to;
                pos++;
                found=1;
                break;
            }
        }
        if(!found){
            printf("not possible");
            return 0;
        }
    }
    if(currentState==finalState){
        printf("Accepted");
    }
    else{
        printf("Rejected");
    }
    return 0;

}