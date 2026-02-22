#ifndef LISTAR_H
#define LISTAR
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"

void listarAlunosAproRepro(SystemContext *sistema);
bool receberCodigoDisciplinaParaConsulta(SystemContext *sistema);
void consultarAprovadosDisciplina(SystemContext *sistema);

#endif