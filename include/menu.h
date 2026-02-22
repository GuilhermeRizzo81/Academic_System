#ifndef MENU_H
#define MENU_H
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"
#include "disciplina.h"
#include "aluno.h"
#include "notas.h"
#include "boletim.h"
#include "listar.h"

void apresentarMenu(SystemContext *sistema);
void apresentarRegras();

#endif
