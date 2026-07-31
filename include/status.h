#ifndef STATUS_H
#define STATUS_H

/**
 * @file status.h
 * @brief Enum de status global, compartilhado por todos os TADs do projeto.
 *
 * IMPORTANTE: este arquivo deve ser IDÊNTICO em todo o repositório.
 * Não crie uma cópia divergente — se precisar de um novo código de erro,
 * alinhe com o restante do grupo antes de alterar este arquivo, pois ele
 * é incluído por todos os módulos (arvore, hash, lista, fila, pilha, grafo,
 * paciente, main).
 */

typedef enum {
    SUCCESS = 0,
    ERR_NULL_POINTER,
    ERR_NOT_FOUND,
    ERR_DUPLICATE,
    ERR_ALLOCATION_FAIL,
    ERR_INVALID_INPUT,
    ERR_EMPTY_STRUCTURE
} Status;

/**
 * @brief Converte um Status em uma mensagem legível para o usuário final.
 *        Use isso no main.c/ui.c em vez de exibir o código numérico cru.
 * @param status Código de status a ser traduzido.
 * @return String constante (não deve ser liberada pelo chamador).
 * @complexity O(1)
 */
const char* status_para_mensagem(Status status);

#endif /* STATUS_H */
