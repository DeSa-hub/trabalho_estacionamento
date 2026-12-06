#ifndef HASH_H
#define HASH_H

typedef struct NoHash
  {
  int id;
  int tam;        /* tamanho em cm */
  int inicio;     /* posicao em cm, -1 se estiver na fila */
  char estado;    /* 'E' estacionado, 'A' aguardando */
  struct NoHash *prox;
  } NoHash;

typedef struct
  {
  NoHash **baldes;
  int tamanho;
  int qtd;
  } TabelaHash;

void inicializar_hash(TabelaHash *t, int tam_inicial);
NoHash *buscar_hash(TabelaHash *t, int id);
void inserir_hash(TabelaHash *t, int id, int tam, int inicio, char estado);
int remover_hash(TabelaHash *t, int id);
void imprimir_hash(TabelaHash *t);
void liberar_hash(TabelaHash *t);

#endif
