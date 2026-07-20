#include <stdio.h>
#include <stdbool.h>

#define MAX_STATES 30
#define MAX_SYMBOLS 10

int nfa_states, nfa_symbols;
char symbols[MAX_SYMBOLS];
int trans[MAX_STATES][MAX_SYMBOLS][MAX_STATES]; 

int nfa_final_count;
int nfa_finals[MAX_STATES];

int main() {
    printf("           NFA to DFA Conversion                    \n");
    
    printf("[INPUT]\n");
    printf("Example Input Format:\n");
    printf("  States: 3\n  Symbols: ab\n  Transitions: 0 a 1, 1 b 2\n\n");
    
    printf("Enter number of NFA states (e.g., 3 means q0, q1, q2): ");
    scanf("%d", &nfa_states);
    
    printf("Enter number of input symbols: ");
    scanf("%d", &nfa_symbols);
    
    printf("Enter the symbols together (e.g., 'ab' or '01'): ");
    char sym_str[100];
    scanf("%s", sym_str);
    for(int i = 0; i < nfa_symbols; i++) symbols[i] = sym_str[i];

    int t_count;
    printf("Enter number of transitions: ");
    scanf("%d", &t_count);

    for(int i = 0; i < MAX_STATES; i++) {
        for(int s = 0; s < MAX_SYMBOLS; s++)
            for(int j = 0; j < MAX_STATES; j++) trans[i][s][j] = 0;
    }

    printf("Enter %d transitions (Format: From Symbol To):\n", t_count);
    printf("Example: 0 a 1 (means q0 --a--> q1)\n");
    for(int i = 0; i < t_count; i++) {
        int u, v; char c;
        printf("> ");
        scanf("%d %c %d", &u, &c, &v);
        for(int s = 0; s < nfa_symbols; s++) {
            if(symbols[s] == c) {
                trans[u][s][v] = 1;
                break;
            }
        }
    }

    int start_state;
    printf("Enter start state (e.g., 0): ");
    scanf("%d", &start_state);

    printf("Enter number of final states: ");
    scanf("%d", &nfa_final_count);
    printf("Enter the %d final state(s) separated by space: ", nfa_final_count);
    for(int i = 0; i < nfa_final_count; i++) {
        scanf("%d", &nfa_finals[i]);
    }

    printf("\n[PROCESSING STEPS]\n");
    printf("Subset Construction Algorithm (Powerset Construction)\n");
    printf("Definition: δ_DFA([q1,q2,...], a) = {qj | qj ∈ δ_NFA(qi, a) for some qi}\n");
    printf("Algorithm creates DFA states that are subsets of NFA states (2^Q)\n\n");
    int dfa_states[1000];
    int dfa_count = 0;
    int dfa_trans[1000][MAX_SYMBOLS];
    
    int initial_dfa = (1 << start_state);
    dfa_states[dfa_count++] = initial_dfa;

    printf("Step 1: Powerset Construction - Building DFA states from NFA state subsets\n");

    for(int d = 0; d < dfa_count; d++) {
        int current_mask = dfa_states[d];
        printf("  Processing DFA State S%d = {", d);
        int first = 1;
        for(int i = 0; i < nfa_states; i++) {
            if(current_mask & (1<<i)) {
                if(!first) printf(",");
                printf("q%d", i);
                first = 0;
            }
        }
        printf("}\n");

        for(int s = 0; s < nfa_symbols; s++) {
            int to_mask = 0;
            
            for(int i = 0; i < nfa_states; i++) {
                if(current_mask & (1<<i)) {
                    for(int j = 0; j < nfa_states; j++) {
                        if(trans[i][s][j]) to_mask |= (1<<j);
                    }
                }
            }
            
            int next_dfa = to_mask;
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
                printf("    δ_DFA(S%d, '%c') = S%d → {", d, symbols[s], found);
                int first2 = 1;
                for(int k = 0; k < nfa_states; k++) {
                    if(next_dfa & (1<<k)) {
                        if(!first2) printf(",");
                        printf("q%d", k);
                        first2 = 0;
                    }
                }
                printf("}\n");
            } else {
                printf("    δ_DFA(S%d, '%c') = ∅ (dead/trap state)\n", d, symbols[s]);
            }
        }
        printf("\n");
    }

    printf("\n[FINAL OUTPUT]\n");
    printf(" Deterministic Finite Automaton (DFA) \n");
    printf("M_DFA = (Q_DFA, Σ, δ_DFA, q0, F_DFA)\n");
    printf("where:\n");
    printf("  Q_DFA ⊆ 2^Q_NFA = {S0, S1, ..., S%d}\n", dfa_count - 1);
    printf("  Σ = {symbols from NFA}\n");
    printf("  δ_DFA: see transition table\n");
    printf("  q0 = S0 (representing {q%d})\n", start_state);
    printf("  F_DFA = {states containing NFA final states}\n\n");
    printf("--- Complete DFA Transition Table δ_DFA(S, a) ---\n");
    printf("State");
    for(int s = 0; s < nfa_symbols; s++) printf("\t%c", symbols[s]);
    printf("\tAccepting?\n");
    printf("-----");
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
    printf(" DFA Construction Summary\n");
    printf("|Q_DFA| (Total DFA States): %d\n", dfa_count);
    printf("|Q_NFA| (Original NFA States): %d\n", nfa_states);
    printf("Initial DFA State: S0\n");
    printf("Accepting States F_DFA: ");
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
    printf("\nConversion Method: Subset Construction (Powerset Construction)\n");
    printf("Equivalence: L(M_DFA) = L(M_NFA)\n");

    return 0;
}
