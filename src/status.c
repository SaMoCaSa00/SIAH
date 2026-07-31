#include "status.h"

const char* status_para_mensagem(Status status) {
    switch (status) {
        case SUCCESS:              return "Operacao realizada com sucesso.";
        case ERR_NULL_POINTER:     return "Erro interno: ponteiro nulo fornecido.";
        case ERR_NOT_FOUND:        return "Registro nao encontrado.";
        case ERR_DUPLICATE:        return "Registro ja existente (duplicado).";
        case ERR_ALLOCATION_FAIL:  return "Falha ao alocar memoria.";
        case ERR_INVALID_INPUT:    return "Entrada invalida fornecida pelo usuario.";
        case ERR_EMPTY_STRUCTURE:  return "Estrutura vazia; operacao nao pode ser realizada.";
        default:                   return "Status desconhecido.";
    }
}
