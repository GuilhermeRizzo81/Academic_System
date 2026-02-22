#ifndef MEMORY_H
#define MEMORY_H
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"   
#include "input.h"

void inicializarCursos(SystemContext *sistema);
bool alocarEspacoAluno(SystemContext *sistema ,int indexCurso);
bool alocarEspacoDisciplina(SystemContext *sistema, int indexCurso);
void liberarEspacoDisciplina(SystemContext *sistema);

#endif
