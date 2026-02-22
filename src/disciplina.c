#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 

#include "disciplina.h"
#include "models.h"
#include "input.h"
#include "memoria.h"

void cadastrarDisciplinas(SystemContext *sistema) {
    int cursoIndex;
    printf("\n\n===>> CADASTRO DE DISCIPLINAS\nSelecione um curso para adicionar a disciplina ou selecione 0 para retornar ao menu principal:\n\n");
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
                sistema->resultadoInput = !jaExistemAlunosCadastrados(cursoIndex, sistema);
            }
        }

    }

    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberNome("Digite o nome da disciplina: ", sistema);
    }
    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberCodigoDisciplina(sistema);
    }
    sistema->resultadoInput = false;
    while(!sistema->resultadoInput) {
        sistema->resultadoInput = receberCargaHrDisciplina(sistema);
    }

    if(!setDisciplina(sistema, cursoIndex)) {
        return;
    }
}

bool jaExistemAlunosCadastrados(int indexCurso, SystemContext *sistema) {
    int j = 0;
    bool sentinela = false;

    while((j < sistema->cursos[indexCurso].contadorDisciplinas) && (!sentinela)) {
        if(sistema->cursos[indexCurso].gradeCurricular[j].contadorAlunos > 0) {
            sentinela = true;
        }
        j++;
    }

    if(sentinela) {
        exibirMensagem("Esse curso ja possue alunos cadastrados (leia as regras de uso para mais detalhes)");
        return true;
    }
    else return false;
    
}

bool receberCodigoDisciplina(SystemContext *sistema) {
    printf("\nDigite o codigo da disciplina(o codigo varia de 0 a 100): \n");
    scanf("%d", &sistema->codigoBuffer);
    while(getchar() != '\n');

    if((verificarOverflowNumero(sistema->codigoBuffer, 0, 100))) {
        return false;
    }
    else if(certificarCodigoDuplicado(sistema)) {
        return false;
    }
    else {
        if(sistema->codigoBuffer == 0) {
            exibirMensagem("Esse numero nao pode ser usado");
            return false;
        }
        else return true;
    }
}

bool certificarCodigoDuplicado(SystemContext *sistema) {
    int i = 0;
    int j = 0;
    bool sentinela = false;

    while((i < NUM_CURSOS) && (!sentinela)) {

        if(sistema->cursos[i].contadorDisciplinas > 0) {

            while((j < sistema->cursos[i].contadorDisciplinas) && (!sentinela)) {

                if((sistema->cursos[i].gradeCurricular[j].codigo) == sistema->codigoBuffer) {
                    sentinela = true;
                }
                j++;

            }

        }
        i++;

    }

    if(sentinela) {
        exibirMensagem("Esse codigo esta sendo utilizado por outra disciplina");
        return true;
    }
    else return false;
}

bool receberCargaHrDisciplina(SystemContext *sistema) {
    printf("\nDigite a carga horaria da disciplina:\n(Em horas. Nao e necessario adicionar sufixos para indicar horas e minutos) \n");
    scanf("%f", &sistema->horarioBuffer);
    while(getchar() != '\n');

    if(verificarOverflowNumero(sistema->horarioBuffer, 0, 1000)) {
        return false;
    }
    else return true;

}

bool setDisciplina(SystemContext *sistema, int indexCurso) {
    if(alocarEspacoDisciplina(sistema, indexCurso)) {
        int indexGradeCurricular = sistema->cursos[indexCurso].contadorDisciplinas - 1;
        //Obs: Variavel utilizada apenas para abreviação da menção, com a finalidade de facilitar a leitura

        strcpy(sistema->cursos[indexCurso].gradeCurricular[indexGradeCurricular].nome, sistema->nomeBuffer);
        sistema->cursos[indexCurso].gradeCurricular[indexGradeCurricular].codigo = sistema->codigoBuffer;
        sistema->cursos[indexCurso].gradeCurricular[indexGradeCurricular].cargaHoraria = sistema->horarioBuffer;
        sistema->cursos[indexCurso].gradeCurricular[indexGradeCurricular].contadorAlunos = 0;
        sistema->cursos[indexCurso].gradeCurricular[indexGradeCurricular].turma = NULL;

        printf(GREEN_COLOR"\n===> A Disciplina: %s foi adicionada com sucesso.\n"GREEN_COLOR_RESET, sistema->nomeBuffer);
        return true;
    }
    else {
        return false;
    }
    
}

