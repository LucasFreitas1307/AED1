#include <stdio.h>
#include <string.h>

#define MAX 1000005

/* Pilha de caracteres: guarda os delimitadores que abriram */
typedef struct {
    char dados[MAX];
    int topo;
} Pilha;

Pilha p;
char expr[MAX];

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

/* Retorna o delimitador de abertura que casa com o de fechamento c */
char par(char c) {
    if (c == ')') return '(';
    if (c == ']') return '[';
    return '{';
}

int balanceada(const char *s) {
    inicializar(&p);
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            empilhar(&p, c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (vazia(&p) || desempilhar(&p) != par(c))
                return 0;
        }
        /* outros simbolos sao ignorados */
    }
    return vazia(&p);
}

int main(void) {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        scanf("%s", expr);
        puts(balanceada(expr) ? "sim" : "nao");
    }
    return 0;
}
