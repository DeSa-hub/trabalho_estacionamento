#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

static int eh_primo(int n) 
  {
  int i;
  if (n < 2) return 0;
  for (i = 2; i * i <= n; i++) 
    {
    if (n % i == 0) return 0;
    }
  return 1;
  }

static int proximo_primo(int n) 
  {
  int p = n + 1;
  while (!eh_primo(p)) 
    {
    p++;
    }
  return p;
  }

static int func_hash(int id, int m) 
  {
  return id % m;
  }

void inicializar_hash(TabelaHash *t, int tam_inicial) 
  {
  int i;

  t->tamanho = eh_primo(tam_inicial) ? tam_inicial : proximo_primo(tam_inicial);
  t->qtd = 0;
  t->baldes = (NoHash **)malloc((size_t)t->tamanho * sizeof(NoHash *));
  if (t->baldes == NULL) 
    {
    fprintf(stderr, "Erro ao alocar tabela hash.\n");
    exit(EXIT_FAILURE);
    }
  for (i = 0; i < t->tamanho; i++) 
    {
    t->baldes[i] = NULL;
    }
  }

static void redimensionar_hash(TabelaHash *t) 
  {
  int novo_tam = proximo_primo(t->tamanho * 2);
  NoHash **novos_baldes = (NoHash **)malloc((size_t)novo_tam * sizeof(NoHash *));
  int i;

  if (novos_baldes == NULL) 
    {
    fprintf(stderr, "Erro ao redimensionar tabela hash.\n");
    exit(EXIT_FAILURE);
    }
  for (i = 0; i < novo_tam; i++) 
    {
    novos_baldes[i] = NULL;
    }

  for (i = 0; i < t->tamanho; i++) 
    {
    NoHash *atual = t->baldes[i];
    while (atual != NULL) 
      {
      NoHash *prox = atual->prox;
      int idx = func_hash(atual->id, novo_tam);
      atual->prox = novos_baldes[idx];
      novos_baldes[idx] = atual;
      atual = prox;
      }
    }

  free(t->baldes);
  t->baldes = novos_baldes;
  t->tamanho = novo_tam;
  }

NoHash *buscar_hash(TabelaHash *t, int id) 
  {
  int idx = func_hash(id, t->tamanho);
  NoHash *atual = t->baldes[idx];

  while (atual != NULL) 
    {
    if (atual->id == id) return atual;
    atual = atual->prox;
    }
  return NULL;
  }

void inserir_hash(TabelaHash *t, int id, int tam, int inicio, char estado) 
  {
  int idx;
  NoHash *novo;

  if ((double)(t->qtd + 1) / t->tamanho > 0.75) 
    {
    redimensionar_hash(t);
    }

  novo = (NoHash *)malloc(sizeof(NoHash));
  if (novo == NULL) 
    {
    fprintf(stderr, "Erro ao alocar registro na hash.\n");
    exit(EXIT_FAILURE);
    }

  idx = func_hash(id, t->tamanho);
  novo->id = id;
  novo->tam = tam;
  novo->inicio = inicio;
  novo->estado = estado;
  novo->prox = t->baldes[idx];
  t->baldes[idx] = novo;
  t->qtd++;
  }

int remover_hash(TabelaHash *t, int id) 
  {
  int idx = func_hash(id, t->tamanho);
  NoHash *atual = t->baldes[idx];
  NoHash *ant = NULL;

  while (atual != NULL) 
    {
    if (atual->id == id) 
      {
      if (ant == NULL) 
        {
        t->baldes[idx] = atual->prox;
        }
      else 
        {
        ant->prox = atual->prox;
        }
      free(atual);
      t->qtd--;
      return 1;
      }
    ant = atual;
    atual = atual->prox;
    }
  return 0;
  }

void imprimir_hash(TabelaHash *t) 
  {
  int i;
  double carga = (double)t->qtd / t->tamanho;

  printf("Tabela Hash (m=%d, registros=%d, fator de carga=%.2f):\n",
         t->tamanho, t->qtd, carga);

  for (i = 0; i < t->tamanho; i++) 
    {
    NoHash *atual = t->baldes[i];
    printf("  [%d]: ", i);
    if (atual == NULL) 
      {
      printf("NULL\n");
      }
    else 
      {
      while (atual != NULL) 
        {
        if (atual->estado == 'E') 
          {
          printf("(id=%d, %.2fm, ini=%.2f, E)",
                 atual->id, atual->tam / 100.0, atual->inicio / 100.0);
          }
        else 
          {
          printf("(id=%d, %.2fm, ini=-, A)",
                 atual->id, atual->tam / 100.0);
          }
        if (atual->prox != NULL) 
          {
          printf(" -> ");
          }
        atual = atual->prox;
        }
      printf("\n");
      }
    }
  }

void liberar_hash(TabelaHash *t) 
  {
  int i;
  for (i = 0; i < t->tamanho; i++) 
    {
    NoHash *atual = t->baldes[i];
    while (atual != NULL) 
      {
      NoHash *prox = atual->prox;
      free(atual);
      atual = prox;
      }
    }
  free(t->baldes);
  t->baldes = NULL;
  t->tamanho = 0;
  t->qtd = 0;
  }
