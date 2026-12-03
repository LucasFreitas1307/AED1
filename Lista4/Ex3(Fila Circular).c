#include <stdio.h>

#define CAPACIDADE_MAXIMA 2005   /* q <= 2000, então a pilha nunca passa disso */

/* Fila circular (a única estrutura que a pilha pode usar) */
typedef struct {
    long long elementos[CAPACIDADE_MAXIMA];
    int inicio;
    int quantidade;
} Fila;

void inserirNaFila(Fila *fila, long long valor) {
    int posicaoFim = (fila->inicio + fila->quantidade) % CAPACIDADE_MAXIMA;
    fila->elementos[posicaoFim] = valor;
    fila->quantidade++;
}

long long removerDaFila(Fila *fila) {
    long long valor = fila->elementos[fila->inicio];
    fila->inicio = (fila->inicio + 1) % CAPACIDADE_MAXIMA;
    fila->quantidade--;
    return valor;
}

/* Pilha implementada com UMA fila.
   Invariante: a frente da fila é sempre o topo da pilha. */
typedef struct {
    Fila fila;
} Pilha;

void empilhar(Pilha *pilha, long long valor) {
    inserirNaFila(&pilha->fila, valor);
    /* gira os elementos antigos para trás do novo,
       deixando o novo na frente (topo) */
    int elementosAntigos = pilha->fila.quantidade - 1;
    for (int giro = 0; giro < elementosAntigos; giro++)
        inserirNaFila(&pilha->fila, removerDaFila(&pilha->fila));
}

int estaVazia(Pilha *pilha) {
    return pilha->fila.quantidade == 0;
}

long long topo(Pilha *pilha) {
    return pilha->fila.elementos[pilha->fila.inicio];
}

long long desempilhar(Pilha *pilha) {
    return removerDaFila(&pilha->fila);
}

int tamanho(Pilha *pilha) {
    return pilha->fila.quantidade;
}

void limpar(Pilha *pilha) {
    pilha->fila.inicio = 0;
    pilha->fila.quantidade = 0;
}

int main(void) {
    int quantidadeComandos;
    scanf("%d", &quantidadeComandos);

    static Pilha pilha;   /* static: começa zerada (inicio = 0, quantidade = 0) */

    for (int comandoAtual = 0; comandoAtual < quantidadeComandos; comandoAtual++) {
        char comando;
        scanf(" %c", &comando);

        if (comando == 'P') {                    /* push */
            long long valor;
            scanf("%lld", &valor);
            empilhar(&pilha, valor);
        } else if (comando == 'O') {             /* pop */
            if (estaVazia(&pilha)) printf("-1\n");
            else printf("%lld\n", desempilhar(&pilha));
        } else if (comando == 'T') {             /* topo */
            if (estaVazia(&pilha)) printf("-1\n");
            else printf("%lld\n", topo(&pilha));
        } else if (comando == 'S') {             /* tamanho */
            printf("%d\n", tamanho(&pilha));
        } else if (comando == 'C') {             /* limpa */
            limpar(&pilha);
        }
    }
    return 0;
}
