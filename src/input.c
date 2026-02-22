#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"

void exibirMensagem(char *mensagem) {
    printf(RED_COLOR"\n\n===> Erro. %s.\n\n"RED_COLOR_RESET, mensagem);
}

bool receberResposta(SystemContext *sistema, int numeroMaxOpcoes) {
    if((scanf("%d", &sistema->resposta) != 1)) {
        while(getchar() != '\n');
        exibirMensagem("Essa opcao nao existe");
        return false;
    }
    else if(!verificarOverflowNumero(sistema->resposta, -1, numeroMaxOpcoes)) {
        while(getchar() != '\n');
        return true;
    }
}

bool verificarOverflowNumero(float numero, int tamanhoMin, int tamanhoMax) {
    if((numero < tamanhoMin) || (numero > tamanhoMax)) {
        exibirMensagem("Esse numero nao pode ser usado");
        return true;
    }
    else return false;
}

bool verificarOverflow(char *string, int tamanhoMax) {
    int somador = 0;
    for(int i = 0; *(string + i) != '\0'; i++) {
        somador++;
    }

    if(somador >= tamanhoMax - 1) {
        exibirMensagem("Voce ultrapassou o limite de caracteres"); 
        return true;
    }
    else return false;
}

bool saoApenasEspacosVazios(char *string, int tamanho) {
    int somador = 0;
    for(int i = 0; string[i] != '\0'; i++) {
        if(*(string + i) == ' ') {
            somador++;
        }
    }

    if(somador == tamanho) {
        exibirMensagem("Este nome nao faz sentido"); 
        return true;
    }
    else return false;
}

void suspenderExecucao() {
    printf("\n| Pressione qualquer tecla para continuar\n");
    getchar();
}

bool receberNome(char *mensagemInicial, SystemContext *sistema) {
    printf("%s\n", mensagemInicial);
    fgets(sistema->nomeBuffer, sizeof(sistema->nomeBuffer), stdin);
    sistema->nomeBuffer[strcspn(sistema->nomeBuffer, "\n")] = '\0';
    
    if(saoApenasEspacosVazios(sistema->nomeBuffer, strlen(sistema->nomeBuffer))) {
        return false;
    }
    else if(verificarOverflow(sistema->nomeBuffer, TAM_MAX_NOME)) {
        return false;
    }
    else return true;
}

bool validarNotas(SystemContext *sistema) {
    printf("Digite a nota do primeiro e segundo semestre (separe por espaco): \n");
    scanf("%f%f", &sistema->numeroBuffer, &sistema->numeroBuffer2);
    while(getchar() != '\n');

    if(verificarOverflowNumero(sistema->numeroBuffer, 0, 10)) {
        return false;
    }
    else if(verificarOverflowNumero(sistema->numeroBuffer2, 0, 10)) {
        return false;
    }
    else {
        return true;
    }
}

