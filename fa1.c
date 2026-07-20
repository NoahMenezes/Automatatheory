#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool numCheck(char c) {
    return (c >= '0' && c <= '9');
}

bool alphaCheck(char c) {
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_'));
}

bool alphaNumCheck(char c) {
    return (alphaCheck(c) || numCheck(c));
}

bool isNumber(char* str) {
    for (int i = 0; str[i] != '\0'; ++i)
        if (!numCheck(str[i]))
            return false;
    return true;
}

bool isKeyword(char* str) {
    char keywords[][15] = {
        "auto", "break", "case", "char", "const", "continue", "default", "do", "double", "else",
        "enum", "extern", "float", "for", "while", "goto", "if", "inline", "int", "long", "register",
        "restrict", "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "_Alignas", "_Alignof", "_Atomic", "_Bool", "_Complex", "_Generic", "_Noreturn", "_Static_assert", "_Thread_local", "alignas", "alignof", "bool", "constexpr", "false", "true", "nullptr"
    };
    int len = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < len; i++)
        if (!strcmp(str, keywords[i]))
            return true;
    return false;
}

bool isIdentifier(char* str) {
    if ((alphaCheck(str[0])) && !isKeyword(str)) {
        for (int i = 1; str[i] != '\0'; i++)
            if (!(alphaNumCheck(str[i])))
                return false;
        return true;
    } else
        return false;
}

int main() {
    while (true) {
        char input[100];
        printf("Enter a string (Press Ctrl+C to exit): ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = 0;
        if (isKeyword(input)) {
            printf("Entered string is a C keyword\n\n");
            continue;
        }
        if (isNumber(input)) {
            printf("Entered string is a number\n\n");
            continue;
        }
        bool isValidId = isIdentifier(input);
        printf("Entered string is a %svalid identifier\n\n", (isValidId) ? "" : "in");
    }
}

