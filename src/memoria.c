#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 

#include "models.h"
#include "memoria.h"
#include "input.h"

void inicializarCursos(SystemContext *sistema) {
    for(int i = 0; i < NUM_CURSOS; i++) {
        sistema->cursos[i].gradeCurricular = NULL;
        sistema->cursos[i].contadorDisciplinas = 0;
        
    }
    strcpy(sistema->cursos[0].nome, "Analise e Desenvolvimento de Sistemas");
    strcpy(sistema->cursos[1].nome, "Ciencias Economicas");
    strcpy(sistema->cursos[2].nome, "Arquitetura e Urbanismo");
}

bool alocarEspacoAluno(SystemContext *sistema, int indexCurso) {
    if (sistema->cursos[indexCurso].contadorDisciplinas == 0) return false;

    for (int i = 0; i < sistema->cursos[indexCurso].contadorDisciplinas; i++) {

        Disciplina *disc = &sistema->cursos[indexCurso].gradeCurricular[i];

        Aluno *tmp = realloc(disc->turma, (disc->contadorAlunos + 1) * sizeof(Aluno));
        if (tmp == NULL) {
            exibirMensagem("Por favor, tente novamente.");
            return false;
        }
        disc->turma = tmp;
        disc->contadorAlunos++;
    }
    return true;
}

bool alocarEspacoDisciplina(SystemContext *sistema, int indexCurso) {
    

    Disciplina *tmp = realloc(
        sistema->cursos[indexCurso].gradeCurricular,
        (sistema->cursos[indexCurso].contadorDisciplinas + 1) * sizeof(Disciplina)
    );

    if (tmp == NULL) {
        exibirMensagem("Por favor, tente novamente.");
        return false; 
    }

    sistema->cursos[indexCurso].gradeCurricular = tmp;
    sistema->cursos[indexCurso].contadorDisciplinas++;
    return true;
}


void liberarEspacoDisciplina(SystemContext *sistema) {
    for(int i = 0; i < NUM_CURSOS; i++) {
        for(int j = 0; j < sistema->cursos[i].contadorDisciplinas; j++) {
            free(sistema->cursos[i].gradeCurricular[j].turma);
        }
        free(sistema->cursos[i].gradeCurricular);
    }
}