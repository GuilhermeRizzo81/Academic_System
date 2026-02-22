#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "notas.h"
#include "input.h"

void inserirNotas(SystemContext *sistema) {

    printf("\n\n===>> INSERCAO DE NOTAS");

    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {

        sistema->resultadoInput = receberMatriculaParaConsulta(sistema);
        if(sistema->codigoBuffer == 0) return;

        sistema->resultadoInput = encontrarAluno(sistema);
    }

    Aluno *aluno = 
        &sistema->cursos[sistema->indexAluno[0]].
        gradeCurricular[sistema->indexAluno[1]].
        turma[sistema->indexAluno[2]]
    ;
    
    printf(GREEN_COLOR"===>> Aluno(a) encontrado(a): %s, matriculado(a) em: %s\n"GREEN_COLOR_RESET, 
        aluno->nome,
        sistema->cursos[aluno->codigoCurso].nome
    );

    int cursoIndex = sistema->indexAluno[0];
    int matricula = 
        sistema->cursos[cursoIndex].
        gradeCurricular[sistema->indexAluno[1]].
        turma[sistema->indexAluno[2]].
        codMatricula;
    ;

    for(int j = 0; j <  sistema->cursos[cursoIndex].contadorDisciplinas; j++) {

        for(int k = 0; k <  sistema->cursos[cursoIndex].gradeCurricular[j].contadorAlunos; k++) {

            Aluno *aluno = & sistema->cursos[cursoIndex].gradeCurricular[j].turma[k];
            if(aluno->codMatricula == matricula) {
                printf("\nDisciplina: %s\n", sistema->cursos[cursoIndex].gradeCurricular[j].nome);

                sistema->resultadoInput = false;
                while(!sistema->resultadoInput) {
                    sistema->resultadoInput = validarNotas(sistema);
                }

                aluno->mediaFinal = (sistema->numeroBuffer + sistema->numeroBuffer2) / 2.0f;
                aluno->notasInformadas = true;
                aluno->statusAprovado = (aluno->mediaFinal >= 6.0f);

            }
        }
    }

    printf(GREEN_COLOR
        "\n===>> As notas foram registradas com sucesso. Status de aprovacao do(a) aluno(a) disponivel.\n"
        GREEN_COLOR_RESET
    );
}

bool receberMatriculaParaConsulta(SystemContext *sistema) {
    printf("\nDigite o numero de matricula do aluno ou selecione 0 para retornar ao menu principal:\n");
    scanf("%d", &sistema->codigoBuffer);
    while(getchar() != '\n');
    
    return !verificarOverflowNumero(sistema->codigoBuffer, -1, 1000);
}

bool encontrarAluno(SystemContext *sistema) {
    int i = 0;
    int j = 0;
    int k = 0;
    bool sentinela = false;
    while((i < NUM_CURSOS) && (!sentinela)) {
        while((j < sistema->cursos[i].contadorDisciplinas) && (!sentinela)) {
            while((k < sistema->cursos[i].gradeCurricular[j].contadorAlunos) && (!sentinela)) {
                if(sistema->cursos[i].gradeCurricular[j].turma[k].codMatricula == sistema->codigoBuffer) {
                    sistema->indexAluno[0] = i;
                    sistema->indexAluno[1] = j;
                    sistema->indexAluno[2] = k;
                    sentinela = true;
                }
                k++;
            }
            j++;
        }
        i++;
    }

    if(!sentinela) {
        exibirMensagem("O aluno nao foi encontrado");
        return false;
    }
    else return true;
}