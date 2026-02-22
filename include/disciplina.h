#ifndef DISCIPLINA_H
#define DISCIPLINA_H
#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "input.h"
#include "memoria.h"

void cadastrarDisciplinas(SystemContext *sistema);
bool jaExistemAlunosCadastrados(int indexCurso, SystemContext *sistema);
bool receberCodigoDisciplina(SystemContext *sistema);
bool certificarCodigoDuplicado(SystemContext *sistema);
bool receberCargaHrDisciplina(SystemContext *sistema);
bool setDisciplina(SystemContext *sistema, int indexCurso);

#endif
