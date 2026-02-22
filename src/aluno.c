#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"
#include "memoria.h"
#include "aluno.h"

void cadastarAluno(SystemContext *sistema) {
    int cursoIndex;
    printf("\n\n===>> STUDENT REGISTRATION\nSelect the course in which you are enrolled or select 0 to return to the main menu:\n\n");
    for(int i = 0; i < NUM_CURSOS; i++) {
        printf("|--> %s: Selecione %d\n", sistema->cursos[i].nome, i + 1);
    }

     sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        if(receberResposta(sistema, 3)) {
            if(sistema->resposta == 0) {
                return;
            }
            else {
                cursoIndex = sistema->resposta - 1;
                sistema->resultadoInput = DisciplinaNaoEstaVazia(sistema , cursoIndex);
            }
        }

    }

    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberNome("Enter the student's name:", sistema);
    }
    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberCodigoMatricula(sistema);
    } 

    if(!setAluno(sistema, cursoIndex)) {
        return;
    } 
}

bool DisciplinaNaoEstaVazia(SystemContext *sistema, int indexCurso) {
    if(sistema->cursos[indexCurso].contadorDisciplinas > 0) {
        return true;
    }
    else {
        exibirMensagem("It is not possible to add students if this course does not yet have subjects");
        return false;
    }
}

bool receberCodigoMatricula(SystemContext *sistema) {
    printf("\nEnter the student's registration number (the number ranges from 1 to 1000):\n");
    scanf("%d", &sistema->codigoBuffer);
    while(getchar() != '\n');

    if((verificarOverflowNumero(sistema->codigoBuffer, -1, 1000))) {
        return false;
    }
    else if(certificarMatriculaDuplicada(sistema)) {
        return false;
    }
    else return true;
}

bool certificarMatriculaDuplicada(SystemContext *sistema) {
    int i = 0;
    int j = 0;
    int k = 0;
    bool sentinela = false;

    while((i < NUM_CURSOS) && (!sentinela)) {
        while((j < sistema->cursos[i].contadorDisciplinas) && (!sentinela)) {
            while((k < sistema->cursos[i].gradeCurricular[j].contadorAlunos) && (!sentinela)) {
                if(sistema->cursos[i].gradeCurricular[j].turma[k].codMatricula == sistema->codigoBuffer) {
                    sentinela = true;
                }
                k++;
            }
            j++;
        }
        i++;
    }

    if(sentinela) {
        exibirMensagem("This registration number already exists");
        return true;
    }
    else return false;
}

bool setAluno(SystemContext *sistema , int IndexCurso) {

    if(alocarEspacoAluno(sistema, IndexCurso)) {

        for(int i = 0; i < sistema->cursos[IndexCurso].contadorDisciplinas; i++) {
            int indexTurma = (sistema->cursos[IndexCurso].gradeCurricular[i].contadorAlunos) - 1;
            
            strcpy(sistema->cursos[IndexCurso].gradeCurricular[i].turma[indexTurma].nome, sistema->nomeBuffer);
            sistema->cursos[IndexCurso].gradeCurricular[i].turma[indexTurma].codMatricula = sistema->codigoBuffer;
            sistema->cursos[IndexCurso].gradeCurricular[i].turma[indexTurma].codigoCurso = IndexCurso;
            sistema->cursos[IndexCurso].gradeCurricular[i].turma[indexTurma].notasInformadas = false;
        }

        printf(GREEN_COLOR"\n===> The student: %s has been successfully registered in %s."GREEN_COLOR_RESET, sistema->nomeBuffer, sistema->cursos[IndexCurso].nome);
        return true;
    }
    else return false;

}


