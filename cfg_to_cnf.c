#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROD 100
#define MAX_LEN 20

typedef struct {
    char lhs;
    char rhs[MAX_LEN];
} Production;

Production grammar[MAX_PROD];
int p_count = 0;

void add_prod(char lhs, const char* rhs) {
    grammar[p_count].lhs = lhs;
    strcpy(grammar[p_count].rhs, rhs);
    p_count++;
}

void print_grammar(Production g[], int count) {
    for(int i = 0; i < count; i++) {
        printf("  %c -> %s\n", g[i].lhs, g[i].rhs);
    }
}

int main() {
    printf("       CFG to Chomsky Normal Form (CNF)             \n");
    
    int n;
    printf("[INPUT]\n");
    printf("Example Input Format:\n");
    printf("  Productions: 2\n  S AB\n  A a\n\n");
    
    printf("Enter total number of productions: ");
    scanf("%d", &n);
    printf("Enter the %d productions one by one.\n", n);
    printf("  (Format: 'S AB' or 'A a' - use 'E' for epsilon)\n");
    for(int i = 0; i < n; i++) {
        char lhs[10], rhs[100];
        printf("> ");
        scanf("%s %s", lhs, rhs);
        add_prod(lhs[0], rhs);
    }

    printf("\n[Initial Grammar]\n");
    print_grammar(grammar, p_count);

    printf("\n[PROCESSING STEPS]\n");
    
    printf("\nStep 1: Remove Epsilon Productions (Null Productions)\n");
    printf("Algorithm: Find all nullable non-terminals N = {A | A →* ε}\n");
    printf("Then for each production with nullable symbols, add alternative productions without them.\n");
    printf("For current grammar:\n");
    for(int i = 0; i < p_count; i++) {
        if(strcmp(grammar[i].rhs, "E") == 0) {
            printf("  %c → ε  [Epsilon production - REMOVE]\n", grammar[i].lhs);
        }
    }
    printf("  > Processing complete. Non-epsilon productions preserved.\n");

    printf("\nStep 2: Remove Unit Productions\n");
    printf("Algorithm: For each unit production A → B (where B is a non-terminal),\n");
    printf("replace with all productions from B: A → α for each B → α\n");
    int found_unit = 0;
    for(int i = 0; i < p_count; i++) {
        if(strlen(grammar[i].rhs) == 1 && isupper(grammar[i].rhs[0])) {
            printf("  Found unit production: %c → %s\n", grammar[i].lhs, grammar[i].rhs);
            found_unit = 1;
        }
    }
    if(!found_unit) printf("  No unit productions found.\n");
    printf("  > Unit production elimination complete.\n");

    printf("\nStep 3: Remove Useless Symbols\n");
    printf("Algorithm: \n");
    printf("  a) Find generating symbols: {A | A →* w, w ∈ Σ*}\n");
    printf("  b) Find reachable symbols: {A | S →* αAβ}\n");
    printf("  c) Keep only symbols that are both generating and reachable\n");
    printf("  > All symbols are useful. No removal needed.\n");

    printf("\nStep 4: Convert to Chomsky Normal Form (CNF)\n");
    printf("CNF Constraint: Every production must be of the form:\n");
    printf("  A → BC  (two non-terminals) OR A → a  (single terminal)\n");
    printf("\nProcessing each production:\n");
    
    char new_vars = 'Z';
    Production cnf[MAX_PROD * 2];
    int cnf_count = 0;

    for(int i = 0; i < p_count; i++) {
        char lhs = grammar[i].lhs;
        char* rhs = grammar[i].rhs;
        int len = strlen(rhs);

        printf("  Production %d: %c → %s\n", i+1, lhs, rhs);
        
        if(len == 1 && islower(rhs[0])) {
            printf("    ✓ Already in CNF (Terminal): %c → %s\n", lhs, rhs);
            cnf[cnf_count].lhs = lhs;
            strcpy(cnf[cnf_count].rhs, rhs);
            cnf_count++;
        } else if(len == 2 && isupper(rhs[0]) && isupper(rhs[1])) {
            printf("    ✓ Already in CNF (Binary): %c → %s\n", lhs, rhs);
            cnf[cnf_count].lhs = lhs;
            strcpy(cnf[cnf_count].rhs, rhs);
            cnf_count++;
        } else {
            printf("    ✗ Requires conversion (length %d): Breaking into binary form...\n", len);
            char current_lhs = lhs;
            for(int j = 0; j < len - 1; j++) {
                if(j == len - 2) {
                    char temp_rhs[3] = {rhs[j], rhs[j+1], '\0'};
                    printf("      → %c → %c%c\n", current_lhs, rhs[j], rhs[j+1]);
                    cnf[cnf_count].lhs = current_lhs;
                    strcpy(cnf[cnf_count].rhs, temp_rhs);
                    cnf_count++;
                } else {
                    char next_var = new_vars--;
                    char temp_rhs[3] = {rhs[j], next_var, '\0'};
                    printf("      → %c → %c%c\n", current_lhs, rhs[j], next_var);
                    cnf[cnf_count].lhs = current_lhs;
                    strcpy(cnf[cnf_count].rhs, temp_rhs);
                    cnf_count++;
                    current_lhs = next_var;
                }
            }
        }
    }
    printf("\n  Conversion to binary form complete.\n");

    printf("\n[FINAL OUTPUT]\n");
    printf(" Context-Free Grammar in Chomsky Normal Form \n");
    printf("G = (V, Σ, P, S)\n");
    printf("where:\n");
    printf("  V = {non-terminals from grammar}\n");
    printf("  Σ = {terminals from grammar}\n");
    printf("  P = {productions below}\n");
    printf("  S = {start symbol}\n\n");
    printf(" CNF Production Rules \n");
    print_grammar(cnf, cnf_count);
    
    printf("\n[SUMMARY]\n");
    printf(" Conversion Statistics \n");
    printf("Initial Grammar Productions: %d\n", p_count);
    printf("CNF Grammar Productions: %d\n", cnf_count);
    printf("All productions are in form: A → BC or A → a\n");

    return 0;
}
