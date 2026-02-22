#ifndef ALUNO_H
#define ALUNO_H
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"
#include "memoria.h"

void cadastarAluno(SystemContext *sistema);
bool DisciplinaNaoEstaVazia(SystemContext *sistema, int indexCurso);
bool receberCodigoMatricula(SystemContext *sistema);
bool certificarMatriculaDuplicada(SystemContext *sistema);
bool setAluno(SystemContext *sistema , int IndexCurso);

#endif
