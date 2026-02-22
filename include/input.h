#ifndef INPUT_H
#define INPUT_H
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"

void exibirMensagem(char *mensagem);
bool receberResposta(SystemContext *sistema, int numeroMaxOpcoes);
bool verificarOverflowNumero(float numero, int tamanhoMin, int tamanhoMax);
bool verificarOverflow(char *string, int tamanhoMax);
bool saoApenasEspacosVazios(char *string, int tamanho);
void suspenderExecucao();
bool receberNome(char *mensagemInicial, SystemContext *sistema);
bool validarNotas(SystemContext *sistema);

#endif
