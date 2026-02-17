#include <stdio.h>
#include <string.h>

#define MAX 10

int nfa[MAX][2][MAX];
int nfa_count[MAX][2];

int dfa_states[MAX][MAX];
int dfa_size[MAX];
int dfa_state_count = 0;

int nfa_states, final_state;

int contains(int *set, int size, int val) {
    for(int i=0;i<size;i++)
        if(set[i]==val) return 1;
    return 0;
}

int is_same_set(int *a, int sizeA, int *b, int sizeB) {
    if(sizeA != sizeB) return 0;
    for(int i=0;i<sizeA;i++)
        if(!contains(b,sizeB,a[i])) return 0;
    return 1;
}

int find_state(int *set, int size) {
    for(int i=0;i<dfa_state_count;i++)
        if(is_same_set(dfa_states[i],dfa_size[i],set,size))
            return i;
    return -1;
}

void add_dfa_state(int *set, int size) {
    for(int i=0;i<size;i++)
        dfa_states[dfa_state_count][i]=set[i];
    dfa_size[dfa_state_count]=size;
    dfa_state_count++;
}

int main() {

    printf("Enter number of NFA states: ");
    scanf("%d",&nfa_states);

    printf("Enter final state: ");
    scanf("%d",&final_state);

    for(int i=0;i<nfa_states;i++) {
        for(int j=0;j<2;j++) {
            printf("Transitions from %d on %d: ",i,j);
            scanf("%d",&nfa_count[i][j]);
            for(int k=0;k<nfa_count[i][j];k++)
                scanf("%d",&nfa[i][j][k]);
        }
    }

    int start[1]={0};
    add_dfa_state(start,1);

    for(int i=0;i<dfa_state_count;i++) {

        for(int input=0;input<2;input++) {

            int newset[MAX];
            int newsize=0;

            for(int j=0;j<dfa_size[i];j++) {
                int s=dfa_states[i][j];

                for(int k=0;k<nfa_count[s][input];k++) {
                    int ns=nfa[s][input][k];

                    if(!contains(newset,newsize,ns))
                        newset[newsize++]=ns;
                }
            }

            if(newsize>0 && find_state(newset,newsize)==-1)
                add_dfa_state(newset,newsize);
        }
    }

    printf("\nDFA States:\n");
    for(int i=0;i<dfa_state_count;i++) {
        printf("State %d: { ",i);
        for(int j=0;j<dfa_size[i];j++)
            printf("%d ",dfa_states[i][j]);
        printf("}\n");
    }

    printf("\nFinal DFA States:\n");
    for(int i=0;i<dfa_state_count;i++) {
        for(int j=0;j<dfa_size[i];j++) {
            if(dfa_states[i][j]==final_state) {
                printf("State %d\n",i);
                break;
            }
        }
    }
}
