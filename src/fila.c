#include "fila.h"
#include <stdlib.h>

/**
 * Cada no do heap guarda o Paciente*, a prioridade e um contador de
 * insercao (usado como criterio de desempate FIFO entre prioridades
 * iguais: quem chegou primeiro sai primeiro).
 */
typedef struct {
    Paciente* paciente;
    int prioridade;
    long ordem_insercao;
} NoFila;

struct Fila {
    NoFila* itens;
    int tamanho;
    int capacidade;
    long proxima_ordem; /* contador monotonico para desempate FIFO */
};

/* ---------------------------------------------------------------------
 * Auxiliares internos (sem prefixo publico — nao aparecem no .h)
 * ------------------------------------------------------------------- */

/** Retorna 1 se o no `a` tem prioridade estritamente maior que `b`. */
static int no_tem_prioridade_maior(const NoFila* a, const NoFila* b) {
    if (a->prioridade != b->prioridade) {
        return a->prioridade > b->prioridade;
    }
    /* Empate: quem inseriu primeiro (ordem menor) vai na frente */
    return a->ordem_insercao < b->ordem_insercao;
}

static void trocar_nos(NoFila* a, NoFila* b) {
    NoFila tmp = *a;
    *a = *b;
    *b = tmp;
}

static void sift_up(Fila* fila, int indice) {
    while (indice > 0) {
        int pai = (indice - 1) / 2;
        if (no_tem_prioridade_maior(&fila->itens[indice], &fila->itens[pai])) {
            trocar_nos(&fila->itens[indice], &fila->itens[pai]);
            indice = pai;
        } else {
            break;
        }
    }
}

static void sift_down(Fila* fila, int indice) {
    while (1) {
        int esq = 2 * indice + 1;
        int dir = 2 * indice + 2;
        int maior = indice;

        if (esq < fila->tamanho && no_tem_prioridade_maior(&fila->itens[esq], &fila->itens[maior])) {
            maior = esq;
        }
        if (dir < fila->tamanho && no_tem_prioridade_maior(&fila->itens[dir], &fila->itens[maior])) {
            maior = dir;
        }
        if (maior == indice) {
            break;
        }
        trocar_nos(&fila->itens[indice], &fila->itens[maior]);
        indice = maior;
    }
}

static int indice_do_prontuario(const Fila* fila, int prontuario) {
    for (int i = 0; i < fila->tamanho; i++) {
        if (paciente_obter_prontuario(fila->itens[i].paciente) == prontuario) {
            return i;
        }
    }
    return -1;
}

static int prioridade_valida(int prioridade) {
    return prioridade == 10 || prioridade == 8 || prioridade == 5 ||
           prioridade == 3 || prioridade == 1;
}

/* ---------------------------------------------------------------------
 * Interface publica
 * ------------------------------------------------------------------- */

Fila* fila_criar(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 16;
    }

    Fila* fila = (Fila*) malloc(sizeof(Fila));
    if (fila == NULL) {
        return NULL;
    }

    fila->itens = (NoFila*) malloc(sizeof(NoFila) * (size_t) capacidade_inicial);
    if (fila->itens == NULL) {
        free(fila);
        return NULL;
    }

    fila->tamanho = 0;
    fila->capacidade = capacidade_inicial;
    fila->proxima_ordem = 0;
    return fila;
}

Status fila_inserir(Fila* fila, Paciente* paciente, int prioridade) {
    if (fila == NULL || paciente == NULL) {
        return ERR_NULL_POINTER;
    }
    if (!prioridade_valida(prioridade)) {
        return ERR_INVALID_INPUT;
    }
    if (indice_do_prontuario(fila, paciente_obter_prontuario(paciente)) != -1) {
        return ERR_DUPLICATE;
    }

    if (fila->tamanho == fila->capacidade) {
        int nova_capacidade = fila->capacidade * 2;
        NoFila* novo_vetor = (NoFila*) realloc(fila->itens, sizeof(NoFila) * (size_t) nova_capacidade);
        if (novo_vetor == NULL) {
            return ERR_ALLOCATION_FAIL;
        }
        fila->itens = novo_vetor;
        fila->capacidade = nova_capacidade;
    }

    NoFila novo;
    novo.paciente = paciente;
    novo.prioridade = prioridade;
    novo.ordem_insercao = fila->proxima_ordem++;

    fila->itens[fila->tamanho] = novo;
    sift_up(fila, fila->tamanho);
    fila->tamanho++;

    return SUCCESS;
}

Status fila_remover_proximo(Fila* fila, Paciente** resultado) {
    if (fila == NULL || resultado == NULL) {
        return ERR_NULL_POINTER;
    }
    if (fila->tamanho == 0) {
        return ERR_EMPTY_STRUCTURE;
    }

    *resultado = fila->itens[0].paciente;

    fila->tamanho--;
    fila->itens[0] = fila->itens[fila->tamanho];
    sift_down(fila, 0);

    return SUCCESS;
}

Status fila_remover_paciente(Fila* fila, int prontuario) {
    if (fila == NULL) {
        return ERR_NULL_POINTER;
    }

    int indice = indice_do_prontuario(fila, prontuario);
    if (indice == -1) {
        return ERR_NOT_FOUND;
    }

    fila->tamanho--;
    fila->itens[indice] = fila->itens[fila->tamanho];

    /* O item movido pode violar a heap para cima ou para baixo */
    sift_down(fila, indice);
    sift_up(fila, indice);

    return SUCCESS;
}

int fila_contem_paciente(const Fila* fila, int prontuario) {
    if (fila == NULL) {
        return 0;
    }
    return indice_do_prontuario(fila, prontuario) != -1;
}

Status fila_consultar_proximo(const Fila* fila, Paciente** resultado) {
    if (fila == NULL || resultado == NULL) {
        return ERR_NULL_POINTER;
    }
    if (fila->tamanho == 0) {
        return ERR_EMPTY_STRUCTURE;
    }
    *resultado = fila->itens[0].paciente;
    return SUCCESS;
}

int fila_tamanho(const Fila* fila) {
    if (fila == NULL) {
        return 0;
    }
    return fila->tamanho;
}

Status fila_listar_ordenada(const Fila* fila, Paciente** vetor_saida, int tamanho_vetor) {
    if (fila == NULL || vetor_saida == NULL) {
        return ERR_NULL_POINTER;
    }
    if (tamanho_vetor < fila->tamanho) {
        return ERR_INVALID_INPUT;
    }

    /* Copia o heap e faz remocoes sucessivas em uma fila temporaria,
     * garantindo ordem de prioridade decrescente sem alterar o original. */
    Fila* copia = fila_criar(fila->tamanho > 0 ? fila->tamanho : 1);
    if (copia == NULL) {
        return ERR_ALLOCATION_FAIL;
    }
    for (int i = 0; i < fila->tamanho; i++) {
        copia->itens[i] = fila->itens[i];
    }
    copia->tamanho = fila->tamanho;
    copia->proxima_ordem = fila->proxima_ordem;

    int i = 0;
    Paciente* p;
    while (fila_remover_proximo(copia, &p) == SUCCESS) {
        vetor_saida[i++] = p;
    }

    fila_destruir(copia);
    return SUCCESS;
}

void fila_destruir(Fila* fila) {
    if (fila == NULL) {
        return;
    }
    free(fila->itens); /* nao libera fila->itens[i].paciente — nao e dono */
    free(fila);
}
