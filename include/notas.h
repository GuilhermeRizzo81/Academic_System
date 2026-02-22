#ifndef NOTAS_H
#define NOTAS
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"

void inserirNotas(SystemContext *sistema);
bool receberMatriculaParaConsulta(SystemContext *sistema);
bool encontrarAluno(SystemContext *sistema);

#endif