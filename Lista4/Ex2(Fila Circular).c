#include <stdio.h>
#include <stdlib.h>

/* Fila circular: quando 'inicio' ou 'fim' chega ao final do vetor,
   volta para o começo (% capacidade). Assim podemos girar a fila
   (tirar da frente e pôr no fim) quantas vezes quisermos sem estourar o vetor. */
typedef struct {
    int *elementos;
    int capacidade;
    int inicio;
    int quantidade;
} FilaCircular;

void criarFila(FilaCircular *fila, int capacidade) {
    fila->elementos = (int *)malloc(sizeof(int) * capacidade);
    fila->capacidade = capacidade;
    fila->inicio = 0;
    fila->quantidade = 0;
}

void inserir(FilaCircular *fila, int valor) {
    int posicaoFim = (fila->inicio + fila->quantidade) % fila->capacidade;
    fila->elementos[posicaoFim] = valor;
    fila->quantidade++;
}

int removerFrente(FilaCircular *fila) {
    int valor = fila->elementos[fila->inicio];
    fila->inicio = (fila->inicio + 1) % fila->capacidade;
    fila->quantidade--;
    return valor;
}

int main(void) {
    int totalPessoas;
    long long passo;
    scanf("%d %lld", &totalPessoas, &passo);

    FilaCircular fila;
    criarFila(&fila, totalPessoas);
    for (int pessoa = 1; pessoa <= totalPessoas; pessoa++) inserir(&fila, pessoa);

    int primeiroEliminado = 1;
    while (fila.quantidade > 1) {
        /* passo pode ser enorme: girar 'quantidade' vezes volta ao mesmo lugar,
           então só precisa girar (passo - 1) mudando a quantidade vezes */
        long long quantidadeGiros = (passo - 1) % fila.quantidade;

        for (long long giro = 0; giro < quantidadeGiros; giro++)
            inserir(&fila, removerFrente(&fila));   /* tira da frente e põe no fim */

        int eliminado = removerFrente(&fila);
        if (!primeiroEliminado) printf(" ");
        printf("%d", eliminado);
        primeiroEliminado = 0;
    }

    int sobrevivente = removerFrente(&fila);
    printf("\n%d\n", sobrevivente);

    free(fila.elementos);
    return 0;
}
