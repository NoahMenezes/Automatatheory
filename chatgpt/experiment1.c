#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isKeyword(char str[]) {
    char keywords[][10] = {
        "int","float","char","if","else","for","while",
        "return","break","continue","void"
    };

    int n = sizeof(keywords) / sizeof(keywords[0]);

    for(int i = 0; i < n; i++)
        if(strcmp(str, keywords[i]) == 0)
            return 1;

    return 0;
}

int isNumber(char str[]) {
    for(int i = 0; str[i] != '\0'; i++)
        if(!isdigit(str[i]))
            return 0;
    return 1;
}

int isIdentifier(char str[]) {
    if(!(isalpha(str[0]) || str[0] == '_'))
        return 0;

    if(isKeyword(str))
        return 0;

    for(int i = 1; str[i] != '\0'; i++)
        if(!(isalnum(str[i]) || str[i] == '_'))
            return 0;

    return 1;
}
int isoperation(char str[]){
    char operators[][5]={
        "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=", "&&", "||", "!", "++", "--"
    };
    int n=sizeof(operators)/sizeof(operators[0]);
    for(int i=0;i<n;i++){
        if(strcmp(str, operators[i])==0){
            return 1;
        }
    }
    return 0;
}
int main() {
    char str[100];

    printf("Enter a string: ");
    scanf("%s", str);

    if(isKeyword(str))
        printf("Keyword\n");
    else if(isNumber(str))
        printf("Number\n");
    else if(isoperation(str)){
        printf("Operator");
    }
    else if(isIdentifier(str))
        printf("Valid Identifier\n");
    else
        printf("Invalid Identifier\n");

    return 0;
}