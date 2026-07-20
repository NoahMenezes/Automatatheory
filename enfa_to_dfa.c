#include <stdio.h>
#include <stdbool.h>

#define MAX_STATES 30
#define MAX_SYMBOLS 10

int nfa_states, nfa_symbols;
char symbols[MAX_SYMBOLS];
int trans[MAX_STATES][MAX_SYMBOLS][MAX_STATES]; 
int e_trans[MAX_STATES][MAX_STATES];

int nfa_final_count;
int nfa_finals[MAX_STATES];

int e_closure(int state_mask) {
    int closure = state_mask;
    bool changed = true;
    while(changed) {
        changed = false;
        for(int i = 0; i < nfa_states; i++) {
            if((closure & (1 << i))) {
                for(int j = 0; j < nfa_states; j++) {
                    if(e_trans[i][j] && !(closure & (1 << j))) {
                        closure |= (1 << j);
                        changed = true;
                    }
                }
            }
        }
    }
    return closure;
}

int main() {
    printf("       Epsilon-NFA to DFA Conversion                \n");
    
    printf("[INPUT]\n");
    printf("Example Input Format:\n");
    printf("  States: 3\n  Symbols: ab\n  Transitions: 0 a 1, 1 E 2\n\n");
    
    printf("Enter number of E-NFA states (e.g., 3 means q0, q1, q2): ");
    scanf("%d", &nfa_states);
    
    printf("Enter number of input symbols (excluding epsilon): ");
    scanf("%d", &nfa_symbols);
    
    printf("Enter the symbols together (e.g., 'ab' or '01'): ");
    char sym_str[100];
    scanf("%s", sym_str);
    for(int i = 0; i < nfa_symbols; i++) symbols[i] = sym_str[i];

    int t_count;
    printf("Enter number of transitions: ");
    scanf("%d", &t_count);

    for(int i = 0; i < MAX_STATES; i++) {
        for(int j = 0; j < MAX_STATES; j++) e_trans[i][j] = 0;
        for(int s = 0; s < MAX_SYMBOLS; s++)
            for(int j = 0; j < MAX_STATES; j++) trans[i][s][j] = 0;
    }

    printf("Enter %d transitions (Format: From Symbol To) - Use 'E' for epsilon:\n", t_count);
    printf("Example: 0 E 1 (means q0 --E--> q1)\n");
    for(int i = 0; i < t_count; i++) {
        int u, v; char c;
        printf("> ");
        scanf("%d %c %d", &u, &c, &v);
        if(c == 'E') {
            e_trans[u][v] = 1;
        } else {
            for(int s = 0; s < nfa_symbols; s++) {
                if(symbols[s] == c) {
                    trans[u][s][v] = 1;
                    break;
                }
            }
        }
    }

    int start_state;
    printf("Enter start state (e.g., 0 for q0): ");
    scanf("%d", &start_state);

    printf("Enter number of final states: ");
    scanf("%d", &nfa_final_count);
    printf("Enter the %d final state(s) separated by space: ", nfa_final_count);
    for(int i = 0; i < nfa_final_count; i++) {
        scanf("%d", &nfa_finals[i]);
    }

    printf("\n[PROCESSING STEPS]\n");
    printf("Subset Construction Algorithm with Epsilon Closure\n");
    
    printf("Step 1: Computing ε-closure for all initial states\n");
    printf("Definition: ε-closure(q) = {states reachable from q using only ε-transitions}\n");
    int closures[MAX_STATES];
    for(int i = 0; i < nfa_states; i++) {
        closures[i] = e_closure(1 << i);
        printf("  ε-closure(q%d) = {", i);
        int first = 1;
        for(int j = 0; j < nfa_states; j++) {
            if(closures[i] & (1<<j)) {
                if(!first) printf(", ");
                printf("q%d", j);
                first = 0;
            }
        }
        printf("}\n");
    }

    printf("\nStep 2: DFA Construction via Subset Construction\n");
    printf("Algorithm: δ_DFA([q1,q2,...], a) = ε-closure(⋃ δ_NFA(qi, a))\n");
    int dfa_states[1000];
    int dfa_count = 0;
    int dfa_trans[1000][MAX_SYMBOLS];
    
    int initial_dfa = e_closure(1 << start_state);
    dfa_states[dfa_count++] = initial_dfa;

    for(int d = 0; d < dfa_count; d++) {
        int current_mask = dfa_states[d];
        printf("  Processing DFA State S%d = ε-closure({", d);
        int first = 1;
        for(int i = 0; i < nfa_states; i++) {
            if(current_mask & (1<<i)) {
                if(!first) printf(",");
                printf("q%d", i);
                first = 0;
            }
        }
        printf("})\n");

        for(int s = 0; s < nfa_symbols; s++) {
            int to_mask = 0;
            for(int i = 0; i < nfa_states; i++) {
                if(current_mask & (1<<i)) {
                    for(int j = 0; j < nfa_states; j++) {
                        if(trans[i][s][j]) to_mask |= (1<<j);
                    }
                }
            }
            int next_dfa = e_closure(to_mask);
            
            int found = -1;
            for(int k = 0; k < dfa_count; k++) {
                if(dfa_states[k] == next_dfa) { found = k; break; }
            }
            if(found == -1 && next_dfa != 0) {
                found = dfa_count;
                dfa_states[dfa_count++] = next_dfa;
            }
            dfa_trans[d][s] = next_dfa == 0 ? -1 : found;
            
            if(next_dfa != 0) {
                printf("    δ(S%d, '%c') = S%d [ε-closure(", d, symbols[s], found);
                int first2 = 1;
                for(int k = 0; k < nfa_states; k++) {
                    if(next_dfa & (1<<k)) {
                        if(!first2) printf(",");
                        printf("q%d", k);
                        first2 = 0;
                    }
                }
                printf(")]\n");
            } else {
                printf("    δ(S%d, '%c') = ∅ (dead state)\n", d, symbols[s]);
            }
        }
        printf("\n");
    }

    printf("\n[FINAL OUTPUT]\n");
    printf(" Deterministic Finite Automaton (DFA) \n");
    printf("M_DFA = (Q_DFA, Σ, δ_DFA, q0, F_DFA)\n");
    printf("where:\n");
    printf("  Q_DFA = {S0, S1, ..., S%d}\n", dfa_count - 1);
    printf("  Σ = {symbols from input}\n");
    printf("  δ_DFA = transition function (see table)\n");
    printf("  q0 = S0 (initial state)\n");
    printf("  F_DFA = {states containing accepting states of ε-NFA} (see below)\n\n");
    printf("--- DFA Transition Table δ_DFA(S, a) ---\n");
    printf("State");
    for(int s = 0; s < nfa_symbols; s++) printf("\t%c", symbols[s]);
    printf("\tAccepting?\n");
    for(int s = 0; s < nfa_symbols; s++) printf("\t--");
    
    for(int d = 0; d < dfa_count; d++) {
        printf("S%d", d);
        for(int s = 0; s < nfa_symbols; s++) {
            if(dfa_trans[d][s] != -1) printf("\tS%d", dfa_trans[d][s]);
            else printf("\t∅");
        }
        
        bool is_final = false;
        for(int i = 0; i < nfa_final_count; i++) {
            if(dfa_states[d] & (1 << nfa_finals[i])) {
                is_final = true;
                break;
            }
        }
        printf("\t%s\n", is_final ? "YES (●)" : "NO");
    }
    
    printf("\n[SUMMARY]\n");
    printf(" DFA Statistics\n");
    printf("|Q_DFA| (Total DFA States): %d\n", dfa_count);
    printf("q0 (Initial State): S0\n");
    printf("F_DFA (Accepting States): ");
    int has_final = 0;
    for(int d = 0; d < dfa_count; d++) {
        bool is_final = false;
        for(int i = 0; i < nfa_final_count; i++) {
            if(dfa_states[d] & (1 << nfa_finals[i])) {
                is_final = true;
                break;
            }
        }
        if(is_final) {
            printf("S%d ", d);
            has_final = 1;
        }
    }
    if(!has_final) printf("None");
    printf("\nConversion Type: ε-NFA → DFA (Subset Construction)\n");
    printf("State Equivalence: S_i ≡ ε-closure(union of NFA states)\n");

    return 0;
}
