#include "fila.h"
#include "paciente.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

Paciente* paciente_stub_criar(const char* nome, const char* cpf, int prontuario);

int main(void) {
    Fila* fila = fila_criar(4);
    assert(fila != NULL);

    Paciente* p1 = paciente_stub_criar("Ana",   "111", 1);
    Paciente* p2 = paciente_stub_criar("Bruno", "222", 2);
    Paciente* p3 = paciente_stub_criar("Carla", "333", 3);

    /* Caso 1: insercao com prioridades diferentes */
    assert(fila_inserir(fila, p1, 5)  == SUCCESS); /* Urgente */
    assert(fila_inserir(fila, p2, 10) == SUCCESS); /* Emergencia */
    assert(fila_inserir(fila, p3, 1)  == SUCCESS); /* Nao urgente */
    assert(fila_tamanho(fila) == 3);

    /* Caso 2: prioridade invalida */
    Paciente* p4 = paciente_stub_criar("Duda", "444", 4);
    assert(fila_inserir(fila, p4, 7) == ERR_INVALID_INPUT);

    /* Caso 3: duplicado (mesmo prontuario) */
    assert(fila_inserir(fila, p1, 8) == ERR_DUPLICATE);

    /* Caso 4: o proximo a ser atendido deve ser o de maior prioridade (Bruno, 10) */
    Paciente* proximo;
    assert(fila_consultar_proximo(fila, &proximo) == SUCCESS);
    assert(paciente_obter_prontuario(proximo) == 2);

    assert(fila_remover_proximo(fila, &proximo) == SUCCESS);
    assert(paciente_obter_prontuario(proximo) == 2);
    assert(fila_tamanho(fila) == 2);

    /* Caso 5: remove um paciente especifico da fila (nao o proximo) */
    assert(fila_remover_paciente(fila, 3) == SUCCESS);
    assert(fila_tamanho(fila) == 1);
    assert(fila_remover_paciente(fila, 999) == ERR_NOT_FOUND);

    /* Caso 6: esvaziar e checar fila vazia */
    assert(fila_remover_proximo(fila, &proximo) == SUCCESS);
    assert(fila_remover_proximo(fila, &proximo) == ERR_EMPTY_STRUCTURE);

    fila_destruir(fila);

    /* stubs de paciente nao pertencem a fila_ — libera manualmente no teste */
    free(p1); free(p2); free(p3); free(p4);

    printf("test_fila: todos os casos passaram.\n");
    return 0;
}
