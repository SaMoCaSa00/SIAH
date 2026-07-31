/**
 * ATENCAO: este arquivo existe apenas para permitir a compilacao e o
 * teste ISOLADO dos modulos fila_ e pilha_ (Secao 7 do guia), antes da
 * integracao com o paciente.c real do colega responsavel.
 *
 * NAO faca merge deste arquivo em src/ nem o inclua no Makefile
 * principal do projeto — ele definiria os mesmos simbolos que o
 * paciente.c oficial (linker error: multiple definition).
 */

#include "paciente.h"
#include <stdlib.h>
#include <string.h>

Paciente* paciente_stub_criar(const char* nome, const char* cpf, int prontuario);

struct Paciente {
    char nome[64];
    char cpf[16];
    int prontuario;
};

int paciente_obter_prontuario(const Paciente* p) {
    return p->prontuario;
}

const char* paciente_obter_nome(const Paciente* p) {
    return p->nome;
}

const char* paciente_obter_cpf(const Paciente* p) {
    return p->cpf;
}

Paciente* paciente_stub_criar(const char* nome, const char* cpf, int prontuario) {
    Paciente* p = (Paciente*) malloc(sizeof(Paciente));
    strncpy(p->nome, nome, sizeof(p->nome) - 1);
    p->nome[sizeof(p->nome) - 1] = '\0';
    strncpy(p->cpf, cpf, sizeof(p->cpf) - 1);
    p->cpf[sizeof(p->cpf) - 1] = '\0';
    p->prontuario = prontuario;
    return p;
}
