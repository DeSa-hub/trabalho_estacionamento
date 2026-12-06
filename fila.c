#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

void inicializar_fila(Fila *f) 
  {
  f->inicio = NULL;
  f->fim = NULL;
  }

int fila_vazia(Fila *f) 
  {
  return f->inicio == NULL;
  }

void enfileirar(Fila *f, int id, int tam) 
  {
  NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
  if (novo == NULL) 
    {
    fprintf(stderr, "Erro ao alocar no da fila.\n");
    exit(EXIT_FAILURE);
    }
  novo->id = id;
  novo->tam = tam;
  novo->prox = NULL;

  if (f->fim == NULL) 
    {
    f->inicio = novo;
    f->fim = novo;
    }
  else 
    {
    f->fim->prox = novo;
    f->fim = novo;
    }
  }

int desenfileirar(Fila *f) 
  {
  NoFila *rem;
  int id;

  if (f->inicio == NULL) return -1;

  rem = f->inicio;
  id = rem->id;
  f->inicio = rem->prox;
  if (f->inicio == NULL) 
    {
    f->fim = NULL;
    }
  free(rem);
  return id;
  }

void imprimir_fila(Fila *f) 
  {
  NoFila *atual = f->inicio;

  printf("Fila de espera: ");
  if (atual == NULL) 
    {
    printf("(vazia)\n");
    return;
    }

  while (atual != NULL) 
    {
    printf("[%d (%.2f m)]", atual->id, atual->tam / 100.0);
    if (atual->prox != NULL) 
      {
      printf(" -> ");
      }
    atual = atual->prox;
    }
  printf("\n");
  }

void liberar_fila(Fila *f) 
  {
  while (!fila_vazia(f)) 
    {
    desenfileirar(f);
    }
  }
