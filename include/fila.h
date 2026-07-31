#ifndef FILA_H
#define FILA_H

#include "status.h"
#include "paciente.h"

/**
 * @file fila.h
 * @brief TAD Fila de Prioridade — fila de atendimento ordenada pela
 *        prioridade clinica do paciente (Funcionalidade III do enunciado).
 *
 * Implementacao interna: heap binario (max-heap) por prioridade.
 * Prioridades validas (Tabela de setores do enunciado):
 *   10 = Emergencia | 8 = Muito urgente | 5 = Urgente
 *    3 = Pouco urgente | 1 = Nao urgente
 *
 * Posse de memoria: a Fila armazena apenas Paciente* (ponteiro), nunca
 * copia ou libera o Paciente apontado (Secao 4 do guia). Quem aloca e
 * libera o Paciente e exclusivamente o modulo paciente_.
 */

typedef struct Fila Fila; /* tipo opaco (Secao 2.2 do guia) */

/**
 * @brief Cria uma fila de prioridade vazia.
 * @param capacidade_inicial Capacidade inicial do heap (>0). Sugestao: 16.
 * @return Ponteiro para a fila criada, ou NULL em caso de falha de alocacao.
 * @complexity O(1)
 */
Fila* fila_criar(int capacidade_inicial);

/**
 * @brief Insere um paciente na fila de atendimento por prioridade.
 * @param fila Ponteiro para a fila (nao pode ser NULL).
 * @param paciente Ponteiro para o paciente ja cadastrado (nao pode ser NULL).
 * @param prioridade Valor de 1 a 10, conforme tabela de setores.
 * @return SUCCESS, ERR_NULL_POINTER, ERR_INVALID_INPUT (prioridade fora da
 *         tabela), ERR_ALLOCATION_FAIL, ou ERR_DUPLICATE se o paciente
 *         (mesmo prontuario) ja estiver presente na fila (Requisito III).
 * @complexity O(log n) — insercao em heap binario.
 */
Status fila_inserir(Fila* fila, Paciente* paciente, int prioridade);

/**
 * @brief Remove e devolve o paciente de maior prioridade da fila
 *        (proximo a ser atendido). Em empate de prioridade, remove o
 *        que chegou primeiro (ordem FIFO por timestamp de insercao).
 * @param fila Ponteiro para a fila (nao pode ser NULL).
 * @param[out] resultado Recebe o ponteiro do paciente removido.
 * @return SUCCESS, ERR_NULL_POINTER, ou ERR_EMPTY_STRUCTURE se a fila
 *         estiver vazia.
 * @complexity O(log n) — remocao da raiz do heap com reordenacao (sift-down).
 */
Status fila_remover_proximo(Fila* fila, Paciente** resultado);

/**
 * @brief Remove um paciente especifico da fila antes do atendimento
 *        (ex.: desistencia, transferencia). Busca pelo prontuario.
 * @param fila Ponteiro para a fila.
 * @param prontuario Numero de prontuario do paciente a remover.
 * @return SUCCESS, ERR_NULL_POINTER, ERR_NOT_FOUND se o prontuario nao
 *         estiver presente na fila.
 * @complexity O(n) — busca linear no heap + O(log n) de reordenacao.
 */
Status fila_remover_paciente(Fila* fila, int prontuario);

/**
 * @brief Verifica se um paciente (por prontuario) ja esta na fila de espera.
 * @param fila Ponteiro para a fila.
 * @param prontuario Numero de prontuario a verificar.
 * @return 1 se presente, 0 caso contrario (ou fila/ponteiro invalido).
 * @complexity O(n)
 */
int fila_contem_paciente(const Fila* fila, int prontuario);

/**
 * @brief Consulta (sem remover) o proximo paciente a ser atendido.
 * @param fila Ponteiro para a fila.
 * @param[out] resultado Recebe o ponteiro do paciente no topo do heap.
 * @return SUCCESS, ERR_NULL_POINTER, ERR_EMPTY_STRUCTURE.
 * @complexity O(1)
 */
Status fila_consultar_proximo(const Fila* fila, Paciente** resultado);

/**
 * @brief Retorna a quantidade de pacientes atualmente em espera.
 * @param fila Ponteiro para a fila.
 * @return Numero de pacientes em espera (0 se fila for NULL).
 * @complexity O(1)
 */
int fila_tamanho(const Fila* fila);

/**
 * @brief Lista todos os pacientes em espera, ordenados por prioridade
 *        decrescente (usado na Funcionalidade VII — pacientes em espera).
 * @param fila Ponteiro para a fila.
 * @param[out] vetor_saida Vetor pre-alocado pelo chamador, com espaco para
 *        pelo menos fila_tamanho(fila) ponteiros de Paciente.
 * @param tamanho_vetor Tamanho do vetor_saida fornecido.
 * @return SUCCESS, ERR_NULL_POINTER, ERR_INVALID_INPUT se o vetor for
 *         pequeno demais.
 * @complexity O(n log n) — copia e ordena por prioridade.
 */
Status fila_listar_ordenada(const Fila* fila, Paciente** vetor_saida, int tamanho_vetor);

/**
 * @brief Libera a estrutura da fila (nos do heap), SEM liberar os
 *        Paciente* armazenados (Secao 4, regra 3 do guia).
 * @param fila Ponteiro para a fila a ser destruida.
 * @complexity O(1)
 */
void fila_destruir(Fila* fila);

#endif /* FILA_H */
