#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_PRODS 20
#define MAX_LEN 256
#define MAX_QUEUE 50000

typedef struct
{
    char lhs;
    char *rhs[MAX_PRODS];
    int count;
} Rule;

typedef struct
{
    char *form;
    int parent;
} Node;

static Rule *grammar = NULL;
static int ruleCount = 0;
static char startSymbol;

static Rule *findRule(char c)
{
    for (int i = 0; i < ruleCount; i++)
    {
        if (grammar[i].lhs == c)
            return &grammar[i];
    }
    return NULL;
}

static int isNonTerminal(char c)
{
    return findRule(c) != NULL;
}

static void addProduction(char lhs, const char *prod)
{
    Rule *r = findRule(lhs);
    if (!r)
    {
        grammar[ruleCount].lhs = lhs;
        grammar[ruleCount].count = 0;
        r = &grammar[ruleCount++];
    }
    r->rhs[r->count] = (char *)malloc(strlen(prod) + 1);
    strcpy(r->rhs[r->count], prod);
    r->count++;
}

static void parseRuleLine(void)
{
    char *line = (char *)malloc(MAX_LEN);
    fgets(line, MAX_LEN, stdin);

    line[strcspn(line, "\n")] = '\0';

    char *arrow = strstr(line, "->");
    if (!arrow)
    {
        printf(" Bad format - skipping.\n");
        free(line);
        return;
    }

    char lhs = '\0';
    for (int i = 0; i < arrow - line; i++)
    {
        if (line[i] != ' ')
        {
            lhs = line[i];
            break;
        }
    }

    if (!lhs)
    {
        printf(" No LHS found - skipping.\n");
        free(line);
        return;
    }

    char *rhs = (char *)malloc(MAX_LEN);
    strcpy(rhs, arrow + 2);

    char *token = strtok(rhs, "|");
    while (token)
    {
        while (*token == ' ')
            token++;
        char *end = token + strlen(token) - 1;
        while (end > token && *end == ' ')
            *end-- = '\0';

        addProduction(lhs, token);
        token = strtok(NULL, "|");
    }

    free(rhs);
    free(line);
}

static void freeQueue(Node *q, int size)
{
    for (int i = 0; i < size; i++)
        free(q[i].form);
    free(q);
}

static int pickPosition(const char *form, int leftmost)
{
    int len = (int)strlen(form);
    if (leftmost)
    {
        for (int i = 0; i < len; i++)
            if (isNonTerminal(form[i]))
                return i;
    }
    else
    {
        for (int i = len - 1; i >= 0; i--)
            if (isNonTerminal(form[i]))
                return i;
    }
    return -1;
}

static void replaceAt(char *out, const char *form, int pos, const char *prod)
{
    out[0] = '\0';
    strncat(out, form, pos);
    if (strcmp(prod, "^") != 0)
        strcat(out, prod);
    strcat(out, form + pos + 1);
}

static int alreadySeen(Node *q, int size, const char *form)
{
    for (int i = 0; i < size; i++)
        if (strcmp(q[i].form, form) == 0)
            return 1;
    return 0;
}

static int derive(const char *target, int leftmost, Node **qOut, int *idxOut)
{
    Node *q = (Node *)malloc(MAX_QUEUE * sizeof(Node));
    char *buf = (char *)malloc(MAX_LEN);
    int front = 0, rear = 0;
    int targetLen = (int)strlen(target);

    q[rear].form = (char *)malloc(MAX_LEN);
    q[rear].form[0] = startSymbol;
    q[rear].form[1] = '\0';
    q[rear].parent = -1;
    rear++;

    while (front < rear)
    {
        const char *cur = q[front].form;

        if (strcmp(cur, target) == 0)
        {
            *qOut = q;
            *idxOut = front;
            free(buf);
            return 1;
        }

        int pos = pickPosition(cur, leftmost);
        if (pos == -1)
        {
            front++;
            continue;
        }

        Rule *r = findRule(cur[pos]);
        for (int p = 0; p < r->count; p++)
        {
            replaceAt(buf, cur, pos, r->rhs[p]);

            if ((int)strlen(buf) <= targetLen && !alreadySeen(q, rear, buf))
            {
                if (rear >= MAX_QUEUE)
                    goto done;
                q[rear].form = (char *)malloc(MAX_LEN);
                strcpy(q[rear].form, buf);
                q[rear].parent = front;
                rear++;
            }
        }
        front++;
    }

done:
    free(buf);
    freeQueue(q, rear);
    return 0;
}

static void printDerivation(Node *q, int idx)
{
    int *path = (int *)malloc(MAX_QUEUE * sizeof(int));
    int count = 0;

    for (int i = idx; i != -1; i = q[i].parent)
        path[count++] = i;

    for (int i = count - 1; i >= 0; i--)
    {
        printf("%s", q[path[i]].form);
        if (i != 0)
            printf(" -> ");
    }
    printf("\n");

    free(path);
}

static void displayGrammar(void)
{
    printf("\n--- Grammar ---\n");

    for (int i = 0; i < ruleCount; i++)
    {
        printf(" %c -> ", grammar[i].lhs);
        for (int j = 0; j < grammar[i].count; j++)
        {
            printf("%s", grammar[i].rhs[j]);
            if (j != grammar[i].count - 1)
                printf(" | ");
        }
        printf("\n");
    }
    printf(" Start symbol: %c\n", startSymbol);
    printf("\n");
}

static void freeGrammar(void)
{
    for (int i = 0; i < ruleCount; i++)
        for (int j = 0; j < grammar[i].count; j++)
            free(grammar[i].rhs[j]);
    free(grammar);
}

int main(void)
{
    grammar = (Rule *)malloc(MAX_RULES * sizeof(Rule));

    int n;
    printf("Enter number of grammar rules: ");
    scanf("%d", &n);
    getchar();

    printf("Enter grammar rules in the form A -> aB | b | ^\n");
    for (int i = 0; i < n; i++)
    {
        printf(" Rule %d: ", i + 1);
        parseRuleLine();
    }

    printf("Enter start symbol: ");
    scanf(" %c", &startSymbol);

    displayGrammar();

    char *str = (char *)malloc(MAX_LEN);

    while (1)
    {
        printf("\nEnter string to check (or 'exit' to quit): ");
        if (scanf("%s", str) != 1)
            break;

        if (strcmp(str, "exit") == 0)
        {
            printf("Goodbye!\n");
            break;
        }

        Node *leftQ = NULL, *rightQ = NULL;
        int leftI = -1, rightI = -1;

        int leftOk = derive(str, 1, &leftQ, &leftI);
        int rightOk = derive(str, 0, &rightQ, &rightI);

        if (leftOk && rightOk)
        {
            printf("String can be derived using BOTH leftmost and rightmost derivations.\n");
            printf("Leftmost : ");
            printDerivation(leftQ, leftI);
            printf("Rightmost : ");
            printDerivation(rightQ, rightI);
        }
        else if (leftOk)
        {
            printf("String can be derived using LEFTMOST derivation only.\n");
            printf("Steps: ");
            printDerivation(leftQ, leftI);
        }
        else if (rightOk)
        {
            printf("String can be derived using RIGHTMOST derivation only.\n");
            printf("Steps: ");
            printDerivation(rightQ, rightI);
        }
        else
        {
            printf("The string CANNOT be derived from the grammar.\n");
        }

        if (leftQ)
        {
            for (int i = 0; i <= leftI; i++)
                free(leftQ[i].form);
            free(leftQ);
        }
        if (rightQ)
        {
            for (int i = 0; i <= rightI; i++)
                free(rightQ[i].form);
            free(rightQ);
        }
    }

    free(str);
    freeGrammar();
    return 0;
}
