#include <stdio.h>   
#include <string.h>  
#include <stdbool.h> 
#include "models.h"
#include "memoria.h"
#include "menu.h"

int main() {
    SystemContext sistema;
    inicializarCursos(&sistema);
    apresentarMenu(&sistema);
    liberarEspacoDisciplina(&sistema);
}