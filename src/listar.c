#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"
#include "listar.h"

void listarAlunosAproRepro(SystemContext *sistema) {
    printf("\n\n===>> LISTAGEM DE APROVADOS E REPROVADOS");
    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberCodigoDisciplinaParaConsulta(sistema);
        if(sistema->codigoBuffer == 0) return;
    }
    consultarAprovadosDisciplina(sistema);
    suspenderExecucao();
}

bool receberCodigoDisciplinaParaConsulta(SystemContext *sistema) {

    printf("\nDigite o codigo da disciplina ou selecione 0 para retornar ao menu principal:");
    scanf("%d", &sistema->codigoBuffer);
    while(getchar() != '\n');
    if(verificarOverflowNumero(sistema->codigoBuffer, -1, 100)) {
        return false;
    }
    else return true;
}

void consultarAprovadosDisciplina(SystemContext *sistema) {
    int i = 0;
    int j = 0;
    
    bool sentinela = false;
    while((i < NUM_CURSOS) && (!sentinela)) {
        j = 0;
        while((j < sistema->cursos[i].contadorDisciplinas) && (!sentinela)) {
            if(sistema->cursos[i].gradeCurricular[j].codigo == sistema->codigoBuffer) {
                sistema->indexDisciplina[0] = i;
                sistema->indexDisciplina[1] = j;
                sentinela = true;
            }
            j++;
        }
        i++;
    }

    if(!sentinela) {
        exibirMensagem("A disciplina nao foi encontrada");
        return;
    }
    else {
       Disciplina *disciplina = 
            &sistema->cursos[sistema->indexDisciplina[0]].
            gradeCurricular[sistema->indexDisciplina[1]]
       ;

       printf("===> Disciplina: %s\n\n", disciplina->nome);
       for(int i = 0; i < disciplina->contadorAlunos; i++) {
            if(disciplina->turma[i].notasInformadas) {
                char statusAprovado[13];
                if(disciplina->turma[i].statusAprovado) {
                    strcpy(statusAprovado, "Aprovado(a)");
                }
                else {
                    strcpy(statusAprovado, "Reprovado(a)");
                }

                printf("- %s: %s\n", disciplina->turma[i].nome, statusAprovado);
            }
            else {
                printf("- %s: nota nao foi informada\n", disciplina->turma[i].nome);
            }
            
       }
       return;
    }
}