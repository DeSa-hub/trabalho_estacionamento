#ifndef FILA_H
#define FILA_H

typedef struct NoFila
  {
  int id;
  int tam;
  struct NoFila *prox;
  } NoFila;

typedef struct
  {
  NoFila *inicio;
  NoFila *fim;
  } Fila;

void inicializar_fila(Fila *f);
int fila_vazia(Fila *f);
void enfileirar(Fila *f, int id, int tam);
int desenfileirar(Fila *f);
void imprimir_fila(Fila *f);
void liberar_fila(Fila *f);

#endif
