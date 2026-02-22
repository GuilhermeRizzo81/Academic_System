#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 

#include "models.h"
#include "menu.h"
#include "input.h"
#include "disciplina.h"
#include "aluno.h"
#include "notas.h"
#include "boletim.h"
#include "listar.h"


void apresentarMenu(SystemContext *sistema) {
    sistema->resposta = 7;

    while(sistema->resposta != -1) {
        sistema->resultadoInput = false;
        while(!sistema->resultadoInput) {
            printf("\n//--------BEM VINDO AO SISTEMA ACADEMICO--------//");
            printf("\n\n|---> Selecione 1 para cadastrar disciplinas\n");
            printf("|---> Selecione 2 para cadastrar alunos\n");
            printf("|---> Selecione 3 para listar aprovados e reprovados\n");
            printf("|---> Selecione 4 para acessar as regras de uso do sistema\n");
            printf("|---> Selecione 5 para inserir notas\n");
            printf("|---> Selecione 6 para gerar um boletim\n");
            printf("|---> Selecione 0 para encerrar o sistema\n");
            sistema->resultadoInput = receberResposta(sistema, 6);
        }

        switch(sistema->resposta) {
            case 1:
                cadastrarDisciplinas(sistema);
                break;
            case 2:
                cadastarAluno(sistema);
                break;
            case 3:
                listarAlunosAproRepro(sistema);
                break;
            case 4:
                apresentarRegras();
                break;
            case 5:
                inserirNotas(sistema);
                break;
            case 6:
                gerarBoletim(sistema);
                break;
            case 0:
                printf("===> Encerrando sistema...");
                sistema->resposta = -1;
                break;
        }
    }
}

void apresentarRegras() {
    printf("\n\n===>> REGRAS DE USO\n");
    printf("- Disciplinas nao podem ter codigos iguais.\n");
    printf("- Alunos nao podem ter numeros de matricula iguais.\n");
    printf("- Alunos podem ser adicionados a um curso apenas se o curso tiver ao menos uma disciplina.\n");
    printf("- A adicao de novas disciplinas a um curso pode apenas ocorrer quando ainda nao houverem alunos cadastrados no curso.\n");
    printf("Dessa forma, busque sempre cadastrar alunos depois de adicionado todas as disciplinas ao curso\n\n");
    suspenderExecucao();
}

