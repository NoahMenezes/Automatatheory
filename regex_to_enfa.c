#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STATES 100
#define MAX_TRANSITIONS 200

typedef struct {
    int from;
    char symbol; 
    int to;
} Transition;

Transition trans[MAX_TRANSITIONS];
int trans_count = 0;
int state_count = 0;

void add_trans(int from, char symbol, int to) {
    trans[trans_count].from = from;
    trans[trans_count].symbol = symbol;
    trans[trans_count].to = to;
    trans_count++;
}

typedef struct {
    int start;
    int end;
} NFAFragment;

NFAFragment stack[100];
int top = -1;

void push(NFAFragment f) { stack[++top] = f; }
NFAFragment pop() { return stack[top--]; }

// Generate a new state ID
int new_state() { return state_count++; }

int main() {
    char regex[100];
    printf("   Regular Expression to Epsilon-NFA (Thompson's)   \n");
    
    printf("[INPUT]\n");
    printf("Enter postfix regular expression.\n");
    printf("  (Use 'E' for epsilon, '.' for concatenation, '|' for union, '*' for Kleene star)\n");
    printf("  Example: ab.c|*\n");
    printf("> ");
    scanf("%s", regex);

    printf("\n[PROCESSING STEPS]\n");
    printf("Thompson's Construction Algorithm:\n");
    printf("For each symbol or operator, build NFA fragment and compose using epsilon transitions.\n\n");
    
    for(int i = 0; regex[i] != '\0'; i++) {
        char c = regex[i];
        if(c == '*') {
            NFAFragment f = pop();
            int s1 = new_state();
            int s2 = new_state();
            add_trans(s1, 'E', f.start);
            add_trans(s1, 'E', s2);
            add_trans(f.end, 'E', f.start);
            add_trans(f.end, 'E', s2);
            NFAFragment res = {s1, s2};
            push(res);
            printf("  Step %d - Kleene Star (*) Operation:\n", i+1);
            printf("    Create new initial state q%d and final state q%d\n", s1, s2);
            printf("    δ(q%d, ε) = {q%d, q%d}\n", s1, f.start, s2);
            printf("    δ(q%d, ε) = {q%d, q%d}\n", f.end, f.start, s2);
            printf("    Result: NFA(q%d, q%d) represents (NFA)*\n\n", s1, s2);
        } else if(c == '.') {
            NFAFragment f2 = pop();
            NFAFragment f1 = pop();
            add_trans(f1.end, 'E', f2.start);
            NFAFragment res = {f1.start, f2.end};
            push(res);
            printf("  Step %d - Concatenation (.) Operation:\n", i+1);
            printf("    Connect final state q%d of first NFA to initial state q%d of second NFA\n", f1.end, f2.start);
            printf("    δ(q%d, ε) = {q%d}\n", f1.end, f2.start);
            printf("    Result: NFA(q%d, q%d) represents (NFA₁ · NFA₂)\n\n", f1.start, f2.end);
        } else if(c == '|') {
            NFAFragment f2 = pop();
            NFAFragment f1 = pop();
            int s1 = new_state();
            int s2 = new_state();
            add_trans(s1, 'E', f1.start);
            add_trans(s1, 'E', f2.start);
            add_trans(f1.end, 'E', s2);
            add_trans(f2.end, 'E', s2);
            NFAFragment res = {s1, s2};
            push(res);
            printf("  Step %d - Union (|) Operation:\n", i+1);
            printf("    Create new initial state q%d and final state q%d\n", s1, s2);
            printf("    δ(q%d, ε) = {q%d, q%d}  (both alternatives)\n", s1, f1.start, f2.start);
            printf("    δ(q%d, ε) = {q%d}  and  δ(q%d, ε) = {q%d}\n", f1.end, s2, f2.end, s2);
            printf("    Result: NFA(q%d, q%d) represents (NFA₁ | NFA₂)\n\n", s1, s2);
        } else {
            int s1 = new_state();
            int s2 = new_state();
            add_trans(s1, c, s2);
            NFAFragment res = {s1, s2};
            push(res);
            printf("  Step %d - Base Symbol '%c':\n", i+1, c);
            printf("    Create states q%d (initial) and q%d (final)\n", s1, s2);
            printf("    δ(q%d, %c) = {q%d}\n", s1, c, s2);
            printf("    Result: NFA(q%d, q%d) recognizes '%c'\n\n", s1, s2, c);
        }
    }

    NFAFragment final_nfa = pop();

    printf("\n[FINAL OUTPUT]\n");
    printf(" Epsilon-NFA Definition \n");
    printf("M = (Q, Σ, δ, q0, F)\n");
    printf("where:\n");
    printf("  Q = {q0, q1, ..., q%d}\n", state_count - 1);
    printf("  Σ = {symbols from regex}\n");
    printf("  δ: transition function (see table below)\n");
    printf("  q0 = q%d (start state)\n", final_nfa.start);
    printf("  F = {q%d} (final state)\n\n", final_nfa.end);
    printf(" Complete Transition Table δ(q, a) \n");
    printf("State\t| Symbol | Next State(s)\n");
    for(int i = 0; i < trans_count; i++) {
        printf(" q%d\t|   %c   | {q%d}\n", trans[i].from, trans[i].symbol, trans[i].to);
    }
    
    printf("\n[SUMMARY]\n");
    printf(" Thompson's Construction Result \n");
    printf("|Q| (Number of States): %d\n", state_count);
    printf("|δ| (Number of Transitions): %d\n", trans_count);
    printf("Initial State q0: q%d\n", final_nfa.start);
    printf("Final State Set F: {q%d}\n", final_nfa.end);
    printf("Type: Epsilon-NFA (contains ε-transitions)\n");

    return 0;
}
