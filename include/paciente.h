#ifndef PACIENTE_H
#define PACIENTE_H

/**
 * @file paciente.h
 * @brief ATENCAO: este e um cabecalho STUB/placeholder.
 *
 * O modulo paciente_ (cadastro central) e responsabilidade de outro
 * integrante do grupo (ver quadro no repositorio: "1 - integracao/
 * persistencia"). Este stub existe apenas para que os modulos fila_ e
 * pilha_ compilem e possam ser testados de forma isolada ANTES da
 * integracao final.
 *
 * Assim que o responsavel publicar o paciente.h definitivo:
 *   1. Substitua este arquivo pelo oficial (git pull / merge).
 *   2. Confirme que os nomes das funcoes abaixo (getters) batem com os
 *      dele; ajuste as chamadas em fila.c / pilha.c se necessario.
 *
 * Regra de posse de memoria (Secao 4 do guia): fila_ e pilha_ NUNCA
 * alocam nem liberam Paciente — apenas armazenam/consultam o ponteiro.
 */

typedef struct Paciente Paciente; /* tipo opaco */

/* Getters minimos que fila_ e pilha_ precisam para exibir/comparar dados.
 * Confirmar assinatura exata com o dono do modulo paciente_. */
int         paciente_obter_prontuario(const Paciente* p);
const char* paciente_obter_nome(const Paciente* p);
const char* paciente_obter_cpf(const Paciente* p);

#endif /* PACIENTE_H */
