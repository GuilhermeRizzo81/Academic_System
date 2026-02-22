#ifndef MODELS_H
#define MODELS_H

#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  
#include <stdbool.h> 

#define TAM_MAX_NOME 50
#define NUM_CURSOS 3
#define TAM_MAX_TURMA 50

#define RED_COLOR "\033[1;31m"
#define RED_COLOR_RESET "\033[0m"

#define GREEN_COLOR "\033[32m"
#define GREEN_COLOR_RESET "\033[0m"

typedef struct {
    char nome[TAM_MAX_NOME];
    int codigoCurso;
    int codMatricula;
    float mediaFinal;
    bool notasInformadas;
    bool statusAprovado;
} Aluno;

typedef struct {
    char nome[TAM_MAX_NOME];
    int codigo;
    float cargaHoraria;
    Aluno *turma;
    int contadorAlunos;
} Disciplina;

typedef struct {
    char nome[TAM_MAX_NOME];
    Disciplina *gradeCurricular;
    int contadorDisciplinas;
} Curso;

typedef struct {
    Curso cursos[NUM_CURSOS];
    int resposta;
    bool resultadoInput;
    char nomeBuffer[50];
    float numeroBuffer;
    float numeroBuffer2;
    int codigoBuffer;
    float horarioBuffer;
    int indexAluno[3];
    int indexDisciplina[2];
} SystemContext;



#endif