#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "boletim.h"
#include "notas.h"


void gerarBoletim(SystemContext *sistema) {
    printf("\n\n===>> GENERATE REPORT CARD");
    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberMatriculaParaConsulta(sistema);
        sistema->resultadoInput = encontrarAluno(sistema);
        if(sistema->codigoBuffer == 0) {
            return;
        }
    }

    Aluno *aluno = 
        &sistema->cursos[sistema->indexAluno[0]].
        gradeCurricular[sistema->indexAluno[1]].
        turma[sistema->indexAluno[2]]
    ;

    printf("\n=========================================================================================================================\n");
    printf("---> NAME: %s\nREGISTRATION: %d\nCOURSE: %s",
        aluno->nome,
        aluno->codMatricula,
        sistema->cursos[aluno->codigoCurso].nome
    );
    printf("\n=========================================================================================================================\n");

    int cursoIndex = sistema->indexAluno[0];

    int matricula = 
        sistema->cursos[cursoIndex].
        gradeCurricular[sistema->indexAluno[1]].
        turma[sistema->indexAluno[2]].
        codMatricula
    ;

    for(int j = 0; j < sistema->cursos[cursoIndex].contadorDisciplinas; j++) {
        for(int k = 0; k < sistema->cursos[cursoIndex].gradeCurricular[j].contadorAlunos; k++) {
            Aluno *aluno = &sistema->cursos[cursoIndex].gradeCurricular[j].turma[k];
            if(aluno->codMatricula == matricula) {

                if(aluno->notasInformadas) {
                    char statusAprovado[13];
                    if(aluno->statusAprovado) {
                        strcpy(statusAprovado, "Passed");
                    }
                    else {
                        strcpy(statusAprovado, "Failed");
                    }

                    printf("\n===> Discipline: %s\n", 
                        sistema->cursos[cursoIndex].gradeCurricular[j].nome
                    );

                    printf("FINAL AVERAGE: %.2f\nSTATUS: %s\n", 
                    aluno->mediaFinal,
                    statusAprovado
                    );
                }
                else {
                    printf("\n===> Discipline: %s\n", 
                        sistema->cursos[cursoIndex].gradeCurricular[j].nome
                    );
                    printf("FINAL AVERAGE: grade not provided\nSTATUS: pending");
                }
                
            }
        }
    }
    printf("\n=========================================================================================================================\n");
    
   suspenderExecucao();
    return;
}