#include <stdio.h>
#include <stdlib.h>

/* Fila com vetor: cada número entra uma vez e sai no máximo uma vez,
   então um vetor com 'quantidadeNumeros' posições é suficiente. */
typedef struct {
    long long *elementos;
    int inicio;
    int fim;
} Fila;

void criarFila(Fila *fila, int capacidade) {
    fila->elementos = (long long *)malloc(sizeof(long long) * capacidade);
    fila->inicio = 0;
    fila->fim = 0;
}

int tamanho(Fila *fila) {
    return fila->fim - fila->inicio;
}

void inserir(Fila *fila, long long valor) {
    fila->elementos[fila->fim] = valor;
    fila->fim++;
}

long long removerFrente(Fila *fila) {
    long long valorRemovido = fila->elementos[fila->inicio];
    fila->inicio++;
    return valorRemovido;
}

int main(void) {
    int quantidadeNumeros;
    long long tamanhoJanela;
    scanf("%d %lld", &quantidadeNumeros, &tamanhoJanela);

    Fila janela;                  /* guarda os últimos (no máximo tamanhoJanela) valores */
    criarFila(&janela, quantidadeNumeros);
    long long somaJanela = 0;     /* soma dos valores dentro da janela */

    for (int indice = 0; indice < quantidadeNumeros; indice++) {
        long long numeroAtual;
        scanf("%lld", &numeroAtual);

        inserir(&janela, numeroAtual);
        somaJanela += numeroAtual;

        /* janela passou do tamanho: tira o valor mais antigo */
        if (tamanho(&janela) > tamanhoJanela)
            somaJanela -= removerFrente(&janela);

        printf("%lld\n", somaJanela);
    }

    free(janela.elementos);
    return 0;
}
