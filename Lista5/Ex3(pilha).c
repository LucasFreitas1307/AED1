#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1024

/* Pilha de caracteres (operadores e parenteses) */
typedef struct {
    char dados[MAX];
    int topo;
} Pilha;

void inicializar(Pilha *p) {
    p->topo = 0;
}

int vazia(Pilha *p) {
    return p->topo == 0;
}

void empilhar(Pilha *p, char c) {
    p->dados[p->topo] = c;
    p->topo++;
}

char desempilhar(Pilha *p) {
    p->topo--;
    return p->dados[p->topo];
}

char topo(Pilha *p) {
    return p->dados[p->topo - 1];
}

int precedencia(char op) {
    switch (op) {
        case '^': return 3;
        case '*': case '/': return 2;
        case '+': case '-': return 1;
    }
    return 0; /* '(' */
}

int eh_operador(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

/* Adiciona um simbolo na saida, separando por espaco */
void adicionar(char *saida, int *n, char c) {
    if (*n > 0) saida[(*n)++] = ' ';
    saida[(*n)++] = c;
}

/* Converte infixa -> posfixa. Retorna 1 se valida, 0 se mal formada. */
int converter(const char *expr, char *saida) {
    Pilha p;
    inicializar(&p);
    int n = 0;

    for (int i = 0; expr[i]; i++) {
        char c = expr[i];

        if (isupper((unsigned char)c) || isdigit((unsigned char)c)) {
            adicionar(saida, &n, c);
        } else if (c == '(') {
            empilhar(&p, c);
        } else if (c == ')') {
            /* desempilha ate achar o '(' correspondente */
            while (!vazia(&p) && topo(&p) != '(')
                adicionar(saida, &n, desempilhar(&p));
            if (vazia(&p)) return 0;   /* ')' sem par */
            desempilhar(&p);           /* descarta o '(' */
        } else if (eh_operador(c)) {
            /* ^ associa a direita: so desempilha precedencia maior.
               Os demais associam a esquerda: desempilha maior ou igual. */
            while (!vazia(&p) && topo(&p) != '(' &&
                   (precedencia(topo(&p)) > precedencia(c) ||
                    (precedencia(topo(&p)) == precedencia(c) && c != '^')))
                adicionar(saida, &n, desempilhar(&p));
            empilhar(&p, c);
        }
    }

    while (!vazia(&p)) {
        char op = desempilhar(&p);
        if (op == '(') return 0;       /* '(' sem par */
        adicionar(saida, &n, op);
    }
    saida[n] = '\0';
    return 1;
}

int main(void) {
    char linha[MAX], saida[2 * MAX];

    while (fgets(linha, sizeof linha, stdin)) {
        linha[strcspn(linha, "\r\n")] = '\0';
        if (linha[0] == '\0') continue;   /* ignora linhas vazias */

        printf("%s\n", linha);
        if (converter(linha, saida)) printf("%s\n", saida);
        else printf("Expressao invalida\n");
        printf("\n");
    }
    return 0;
}
