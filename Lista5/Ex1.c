#include <stdio.h>
#include <stdlib.h>

/* Pilha implementada com vetor */
typedef struct {
    long long *dados;
    int topo;       /* quantidade de elementos */
    int capacidade;
} Pilha;

void inicializar(Pilha *p, int cap) {
    p->dados = (long long *) malloc(cap * sizeof(long long));
    p->topo = 0;
    p->capacidade = cap;
}

int vazia(Pilha *p) { return p->topo == 0; }

void empilhar(Pilha *p, long long x) { p->dados[p->topo++] = x; }

long long desempilhar(Pilha *p) { return p->dados[--p->topo]; }

long long topo(Pilha *p) { return p->dados[p->topo - 1]; }

int tamanho(Pilha *p) { return p->topo; }

void limpar(Pilha *p) { p->topo = 0; }

void imprimir(Pilha *p) {
    /* ordem de remocao: do topo para a base */
    for (int i = p->topo - 1; i >= 0; i--) {
        if (i != p->topo - 1) putchar(' ');
        printf("%lld", p->dados[i]);
    }
    putchar('\n');
}

int main(void) {
    int q;
    if (scanf("%d", &q) != 1) return 0;

    Pilha p;
    inicializar(&p, q);

    char cmd[4];
    long long x;
    for (int i = 0; i < q; i++) {
        scanf("%s", cmd);
        switch (cmd[0]) {
            case 'I':
                scanf("%lld", &x);
                empilhar(&p, x);
                break;
            case 'R':
                if (vazia(&p)) printf("-1\n");
                else printf("%lld\n", desempilhar(&p));
                break;
            case 'T':
                if (vazia(&p)) printf("-1\n");
                else printf("%lld\n", topo(&p));
                break;
            case 'S':
                printf("%d\n", tamanho(&p));
                break;
            case 'C':
                limpar(&p);
                break;
            case 'P':
                imprimir(&p);
                break;
        }
    }
    free(p.dados);
    return 0;
}
