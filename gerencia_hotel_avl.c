#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NoAVL {
    int N;             
    int R;             
    int altura;       
    struct NoAVL *esquerda;
    struct NoAVL *direita;
} NoAVL;

int max(int a, int b) { 
	return (a > b) ? a : b; 
}
int altura_avl(NoAVL *n) { 
	return (n == NULL) ? 0 : n->altura; 
}
int fator_balanceamento(NoAVL *n) { 
	return (n == NULL) ? 0 : altura_avl(n->esquerda) - altura_avl(n->direita); 
}
void atualizar_altura(NoAVL *n) { 
	if (n != NULL) n->altura = 1 + max(altura_avl(n->esquerda), altura_avl(n->direita)); 
}

NoAVL *rotacao_direita(NoAVL *y) {
    NoAVL *x = y->esquerda;
    NoAVL *T2 = x->direita;
    x->direita = y;
    y->esquerda = T2;
    atualizar_altura(y);
    atualizar_altura(x);
    return x;
}

NoAVL *rotacao_esquerda(NoAVL *x) {
    NoAVL *y = x->direita;
    NoAVL *T2 = y->esquerda;
    y->esquerda = x;
    x->direita = T2;
    atualizar_altura(x);
    atualizar_altura(y);
    return y;
}

NoAVL *inserir_avl(NoAVL *no, int N_quarto, int R_repositorio, int profundidade, int *nivel_out) {
    if (no == NULL) {
        NoAVL *novo = (NoAVL *)malloc(sizeof(NoAVL));
        if (!novo) { 
			fprintf(stderr, "Erro de alocacao.\n"); 
			exit(EXIT_FAILURE); 
		}
        novo->N = N_quarto;
        novo->R = R_repositorio;
        novo->altura = 1;
        novo->esquerda = novo->direita = NULL;
        *nivel_out = profundidade;
        printf("quarto %d com repositorio %d inserido no nivel %d\n", N_quarto, R_repositorio, *nivel_out);
        return novo;
    }

    if (N_quarto < no->N) {
        no->esquerda = inserir_avl(no->esquerda, N_quarto, R_repositorio, profundidade + 1, nivel_out);
    } else if (N_quarto > no->N) {
        no->direita = inserir_avl(no->direita, N_quarto, R_repositorio, profundidade + 1, nivel_out);
    } else {
        *nivel_out = profundidade;
        if (R_repositorio == no->R) {
            printf("ja existe quarto %d no nivel %d com repositorio indicado\n", N_quarto, *nivel_out);
        } else {
            printf("ja existe quarto %d no nivel %d com outro repositorio\n", N_quarto, *nivel_out);
        }
        return no;
    }

    atualizar_altura(no);

    int fb = fator_balanceamento(no);

    if (fb > 1 && N_quarto < no->esquerda->N) return rotacao_direita(no);       
    if (fb < -1 && N_quarto > no->direita->N) return rotacao_esquerda(no);      
    if (fb > 1 && N_quarto > no->esquerda->N) {                                  
        no->esquerda = rotacao_esquerda(no->esquerda);
        return rotacao_direita(no);
    }
    if (fb < -1 && N_quarto < no->direita->N) {                              
        no->direita = rotacao_direita(no->direita);
        return rotacao_esquerda(no);
    }

    return no;
}

void buscar_avl(NoAVL *raiz, int N_quarto) {
    NoAVL *atual = raiz;
    int nivel = 0;

    while (atual != NULL) {
        if (N_quarto == atual->N) {
            printf("Numero: %d, Reservas: %d, Nivel: %d\n", atual->N, atual->R, nivel);
            return;
        } else if (N_quarto < atual->N) {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }
        nivel++;
    }
    printf("nao existe quarto %d\n", N_quarto);
}

void liberar_avl(NoAVL *raiz) {
    if (raiz != NULL) {
        liberar_avl(raiz->esquerda);
        liberar_avl(raiz->direita);
        free(raiz);
    }
}

void executar_avl() {
    char comando[20];
    NoAVL *raiz = NULL;
    int N_quarto, R_repositorio;
    int nivel_temp;
    int num_conjunto = 1;

    printf("Conjunto #%d\n", num_conjunto);

    while (scanf("%19s", comando) != EOF) {
        if (strcmp(comando, "reset") == 0) {
            liberar_avl(raiz);
            raiz = NULL;
            num_conjunto++;
            printf("\nConjunto #%d\n", num_conjunto);
            continue;
        }

        if (strcmp(comando, "inserir") == 0) {
            if (scanf("%d %d", &N_quarto, &R_repositorio) != 2) break;
            raiz = inserir_avl(raiz, N_quarto, R_repositorio, 0, &nivel_temp);
        } else if (strcmp(comando, "getReservas") == 0) {
            if (scanf("%d", &N_quarto) != 1) break;
            buscar_avl(raiz, N_quarto);
        } else {
            continue;
        }
    }

    liberar_avl(raiz);
    printf("\n");
}

int main() {
 executar_avl();
 return 0;
}