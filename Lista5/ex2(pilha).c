#include <stdio.h>
#include <stdlib.h>

/* Pilha implementada com vetor */
typedef struct {
    long long *dados;
    int topo;
} Pilha;

void inicializar(Pilha *p, int cap) {
    p->dados = (long long *) malloc(cap * sizeof(long long));
    p->topo = 0;
}

int vazia(Pilha *p) {
    return p->topo == 0;
}

void empilhar(Pilha *p, long long x) {
    p->dados[p->topo] = x;
    p->topo++;
}

long long desempilhar(Pilha *p) {
    p->topo--;
    return p->dados[p->topo];
}

long long topo(Pilha *p) {
    return p->dados[p->topo - 1];
}

void limpar(Pilha *p) {
    p->topo = 0;
}

/* Fila com duas pilhas:
   - entrada: recebe as insercoes
   - saida:   guarda os elementos na ordem de remocao (frente no topo)
   Quando 'saida' esvazia, transfere-se tudo de 'entrada' para 'saida',
   invertendo a ordem. Cada elemento e movido no maximo uma vez,
   entao o custo amortizado de cada operacao e O(1). */
typedef struct {
    Pilha entrada, saida;
} Fila;

void fila_inicializar(Fila *f, int cap) {
    inicializar(&f->entrada, cap);
    inicializar(&f->saida, cap);
}

int fila_tamanho(Fila *f) {
    return f->entrada.topo + f->saida.topo;
}

void fila_inserir(Fila *f, long long x) {
    empilhar(&f->entrada, x);
}

void transferir(Fila *f) {
    if (vazia(&f->saida))
        while (!vazia(&f->entrada))
            empilhar(&f->saida, desempilhar(&f->entrada));
}

long long fila_remover(Fila *f) {
    transferir(f);
    return desempilhar(&f->saida);
}

long long fila_frente(Fila *f) {
    transferir(f);
    return topo(&f->saida);
}

void fila_limpar(Fila *f) {
    limpar(&f->entrada);
    limpar(&f->saida);
}

int main(void) {
    int q;
    if (scanf("%d", &q) != 1) return 0;

    Fila f;
    fila_inicializar(&f, q);

    char cmd[4];
    long long x;
    for (int i = 0; i < q; i++) {
        scanf("%s", cmd);
        switch (cmd[0]) {
            case 'I':
                scanf("%lld", &x);
                fila_inserir(&f, x);
                break;
            case 'R':
                if (fila_tamanho(&f) == 0) printf("-1\n");
                else printf("%lld\n", fila_remover(&f));
                break;
            case 'F':
                if (fila_tamanho(&f) == 0) printf("-1\n");
                else printf("%lld\n", fila_frente(&f));
                break;
            case 'S':
                printf("%d\n", fila_tamanho(&f));
                break;
            case 'C':
                fila_limpar(&f);
                break;
        }
    }
    free(f.entrada.dados);
    free(f.saida.dados);
    return 0;
}
