/*
lista.c
Programa para manipular uma lista simplesmente encadeada com operações:
- Inclusão (inserir no final ou em uma posição)
- Consulta (buscar por valor)
- Alteração (alterar o primeiro nó encontrado com um dado valor)
- Remoção (remover o primeiro nó com um dado valor)
- Exibir lista
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int valor;
    struct Node *prox;
} Node;

/* Cria um novo nó com o valor dado */
Node *criar_no(int valor) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) {
        fprintf(stderr, "Memória insuficiente.\n");
        exit(EXIT_FAILURE);
    }
    n->valor = valor;
    n->prox = NULL;
    return n;
}

/* Insere no final da lista */
void inserir_final(Node **head, int valor) {
    Node *novo = criar_no(valor);
    if (*head == NULL) {
        *head = novo;
        return;
    }
    Node *p = *head;
    while (p->prox) p = p->prox;
    p->prox = novo;
}

/* Insere em uma posição (1-based). Se pos <= 1 insere no início.
   Se pos maior que tamanho+1, insere no final. */
void inserir_posicao(Node **head, int valor, int pos) {
    Node *novo = criar_no(valor);
    if (pos <= 1 || *head == NULL) {
        novo->prox = *head;
        *head = novo;
        return;
    }
    Node *p = *head;
    int i = 1;
    while (p->prox && i < pos - 1) {
        p = p->prox;
        i++;
    }
    novo->prox = p->prox;
    p->prox = novo;
}

/* Exibe a lista com posições (1-based) */
void exibir_lista(Node *head) {
    if (!head) {
        printf("[lista vazia]\n");
        return;
    }
    Node *p = head;
    int pos = 1;
    while (p) {
        printf("%d: %d\n", pos, p->valor);
        p = p->prox;
        pos++;
    }
}

/* Consulta — busca todas as ocorrências de um valor e imprime posições */
void consultar(Node *head, int valor) {
    Node *p = head;
    int pos = 1;
    int achou = 0;
    while (p) {
        if (p->valor == valor) {
            if (!achou) printf("Valor %d encontrado nas posições: ", valor);
            printf("%d ", pos);
            achou = 1;
        }
        p = p->prox;
        pos++;
    }
    if (!achou) printf("Valor %d não encontrado na lista.\n", valor);
    else printf("\n");
}

/* Altera o primeiro nó contendo 'valor_antigo' para 'valor_novo'.
   Retorna 1 se alterou, 0 se não encontrou. */
int alterar(Node *head, int valor_antigo, int valor_novo) {
    Node *p = head;
    while (p) {
        if (p->valor == valor_antigo) {
            p->valor = valor_novo;
            return 1;
        }
        p = p->prox;
    }
    return 0;
}

/* Remove a primeira ocorrência de 'valor'. Retorna 1 se removeu, 0 caso contrário. */
int remover(Node **head, int valor) {
    Node *p = *head;
    Node *ant = NULL;
    while (p) {
        if (p->valor == valor) {
            if (ant == NULL) { /* remover primeiro nó */
                *head = p->prox;
            } else {
                ant->prox = p->prox;
            }
            free(p);
            return 1;
        }
        ant = p;
        p = p->prox;
    }
    return 0;
}

/* Libera toda a lista */
void liberar_lista(Node **head) {
    Node *p = *head;
    while (p) {
        Node *t = p;
        p = p->prox;
        free(t);
    }
    *head = NULL;
}

/* Leitura segura de inteiro (retorna 1 se ok, 0 caso EOF/impossível) */
int ler_int(int *out) {
    int r = scanf("%d", out);
    if (r == 1) return 1;
    /* limpar buffer até newline para evitar loop infinito */
    int c;
    while ((c = getchar()) != '\n' && c != EOF) ;
    return 0;
}

int main(void) {
    Node *lista = NULL;
    int opcao = -1;

    while (1) {
        printf("\n--- Lista Simplesmente Encadeada ---\n");
        printf("1 - Inserir no final\n");
        printf("2 - Inserir em posição\n");
        printf("3 - Consultar por valor\n");
        printf("4 - Alterar valor\n");
        printf("5 - Remover valor\n");
        printf("6 - Exibir lista\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");

        if (!ler_int(&opcao)) {
            printf("Entrada inválida. Tente novamente.\n");
            continue;
        }

        if (opcao == 0) break;

        int valor, pos, ok;
        switch (opcao) {
            case 1:
                printf("Valor a inserir: ");
                if (!ler_int(&valor)) { printf("Entrada inválida.\n"); break; }
                inserir_final(&lista, valor);
                printf("Valor inserido no final.\n");
                break;
            case 2:
                printf("Valor a inserir: ");
                if (!ler_int(&valor)) { printf("Entrada inválida.\n"); break; }
                printf("Posição (1 = início): ");
                if (!ler_int(&pos)) { printf("Entrada inválida.\n"); break; }
                inserir_posicao(&lista, valor, pos);
                printf("Valor inserido.\n");
                break;
            case 3:
                printf("Valor a consultar: ");
                if (!ler_int(&valor)) { printf("Entrada inválida.\n"); break; }
                consultar(lista, valor);
                break;
            case 4:
                printf("Valor a alterar (antigo): ");
                if (!ler_int(&valor)) { printf("Entrada inválida.\n"); break; }
                printf("Novo valor: ");
                if (!ler_int(&pos)) { printf("Entrada inválida.\n"); break; } /* reuse pos var as novo valor */
                ok = alterar(lista, valor, pos);
                if (ok) printf("Valor alterado.\n");
                else printf("Valor não encontrado.\n");
                break;
            case 5:
                printf("Valor a remover (remove primeira ocorrência): ");
                if (!ler_int(&valor)) { printf("Entrada inválida.\n"); break; }
                ok = remover(&lista, valor);
                if (ok) printf("Valor removido.\n");
                else printf("Valor não encontrado.\n");
                break;
            case 6:
                printf("Conteúdo da lista:\n");
                exibir_lista(lista);
                break;
            default:
                printf("Opção inválida.\n");
                break;
        }
    }

    liberar_lista(&lista);
    printf("Programa finalizado. Memória liberada.\n");
    return 0;
}