#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

int cmp_posicao(Trecho a, Trecho b) 
  {
  if (a.inicio < b.inicio) return -1;
  if (a.inicio > b.inicio) return 1;
  return 0;
  }

int cmp_vaga(Trecho a, Trecho b) 
  {
  if (a.tam < b.tam) return -1;
  if (a.tam > b.tam) return 1;
  if (a.inicio < b.inicio) return -1;
  if (a.inicio > b.inicio) return 1;
  return 0;
  }

static int altura_no(NoAVL *n) 
  {
  return n ? n->altura : 0;
  }

static int maior_int(int a, int b) 
  {
  return (a > b) ? a : b;
  }

static void atualizar_altura(NoAVL *n) 
  {
  if (n != NULL)  
    {
    n->altura = 1 + maior_int(altura_no(n->esq), altura_no(n->dir));
    }
  }

static int fator_bal(NoAVL *n) 
  {
  if (n == NULL) return 0;
  return altura_no(n->esq) - altura_no(n->dir);
  }

static NoAVL *rotacao_dir(NoAVL *y) 
  {
  NoAVL *x = y->esq;
  NoAVL *t2 = x->dir;

  x->dir = y;
  y->esq = t2;

  atualizar_altura(y);
  atualizar_altura(x);
  return x;
  }

static NoAVL *rotacao_esq(NoAVL *x) 
  {
  NoAVL *y = x->dir;
  NoAVL *t2 = y->esq;

  y->esq = x;
  x->dir = t2;

  atualizar_altura(x);
  atualizar_altura(y);
  return y;
  }

static NoAVL *balancear(NoAVL *no) 
  {
  int fb;

  if (no == NULL) return NULL;
  atualizar_altura(no);
  fb = fator_bal(no);

  if (fb > 1) 
    {
    if (fator_bal(no->esq) < 0) 
      {
      no->esq = rotacao_esq(no->esq);
      }
    return rotacao_dir(no);
    }

  if (fb < -1) 
    {
    if (fator_bal(no->dir) > 0) 
      {
      no->dir = rotacao_dir(no->dir);
      }
    return rotacao_esq(no);
    }

  return no;
  }

static NoAVL *criar_no(Trecho dado) 
  {
  NoAVL *novo = (NoAVL *)malloc(sizeof(NoAVL));
  if (novo == NULL) 
    {
    fprintf(stderr, "Erro ao alocar memoria para no da AVL.\n");
    exit(EXIT_FAILURE);
    }
  novo->dado = dado;
  novo->altura = 1;
  novo->esq = NULL;
  novo->dir = NULL;
  return novo;
  }

NoAVL *inserir_avl(NoAVL *raiz, Trecho dado, FuncCmp cmp) 
  {
  int c;

  if (raiz == NULL) 
    {
    return criar_no(dado);
    }

  c = cmp(dado, raiz->dado);
  if (c < 0) 
    {
    raiz->esq = inserir_avl(raiz->esq, dado, cmp);
    }
  else if (c > 0) 
    {
    raiz->dir = inserir_avl(raiz->dir, dado, cmp);
    }
  else 
    {
    return raiz;
    }

  return balancear(raiz);
  }

static NoAVL *menor_no(NoAVL *no) 
  {
  while (no != NULL && no->esq != NULL) 
    {
    no = no->esq;
    }
  return no;
  }

NoAVL *remover_avl(NoAVL *raiz, Trecho chave, FuncCmp cmp) 
  {
  int c;

  if (raiz == NULL) 
    {
    return NULL;
    }

  c = cmp(chave, raiz->dado);
  if (c < 0) 
    {
    raiz->esq = remover_avl(raiz->esq, chave, cmp);
    }
  else if (c > 0) 
    {
    raiz->dir = remover_avl(raiz->dir, chave, cmp);
    }
  else 
    {
    if (raiz->esq == NULL || raiz->dir == NULL) 
      {
      NoAVL *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
      free(raiz);
      return filho;
      }
    else 
      {
      NoAVL *suc = menor_no(raiz->dir);
      raiz->dado = suc->dado;
      raiz->dir = remover_avl(raiz->dir, suc->dado, cmp);
      }
    }

  return balancear(raiz);
  }

NoAVL *buscar_avl(NoAVL *raiz, Trecho chave, FuncCmp cmp) 
  {
  NoAVL *atual = raiz;
  int c;

  while (atual != NULL) 
    {
    c = cmp(chave, atual->dado);
    if (c == 0) return atual;
    atual = (c < 0) ? atual->esq : atual->dir;
    }
  return NULL;
  }

/* desce na arvore de vagas procurando a menor vaga que comporte tam_min */
NoAVL *buscar_menor_vaga(NoAVL *raiz, int tam_min) 
  {
  NoAVL *candidato = NULL;
  NoAVL *atual = raiz;

  while (atual != NULL) 
    {
    if (atual->dado.tam >= tam_min) 
      {
      candidato = atual;
      atual = atual->esq;
      }
    else 
      {
      atual = atual->dir;
      }
    }
  return candidato;
  }

NoAVL *antecessor_pos(NoAVL *raiz, int inicio) 
  {
  NoAVL *ant = NULL;
  NoAVL *atual = raiz;

  while (atual != NULL) 
    {
    if (atual->dado.inicio < inicio) 
      {
      ant = atual;
      atual = atual->dir;
      }
    else 
      {
      atual = atual->esq;
      }
    }
  return ant;
  }

NoAVL *sucessor_pos(NoAVL *raiz, int inicio) 
  {
  NoAVL *suc = NULL;
  NoAVL *atual = raiz;

  while (atual != NULL) 
    {
    if (atual->dado.inicio > inicio) 
      {
      suc = atual;
      atual = atual->esq;
      }
    else 
      {
      atual = atual->dir;
      }
    }
  return suc;
  }

void imprimir_mapa_em_ordem(NoAVL *raiz) 
  {
  if (raiz == NULL) return;

  imprimir_mapa_em_ordem(raiz->esq);
  if (raiz->dado.ocupado) 
    {
    printf("[%d %.2f] ", raiz->dado.id_veiculo, raiz->dado.tam / 100.0);
    }
  else 
    {
    printf("[livre %.2f] ", raiz->dado.tam / 100.0);
    }
  imprimir_mapa_em_ordem(raiz->dir);
  }

static void imprimir_vagas_rec(NoAVL *no, int nivel, char lado) 
  {
  int i;

  if (no == NULL) return;

  for (i = 0; i < nivel; i++) 
    {
    printf("  ");
    }
  if (nivel == 0) 
    {
    printf("Raiz: ");
    }
  else 
    {
    printf("%c: ", lado);
    }

  printf("%.2f m (ini %.2f) [h=%d, FB=%d]\n",
         no->dado.tam / 100.0,
         no->dado.inicio / 100.0,
         no->altura,
         fator_bal(no));

  imprimir_vagas_rec(no->esq, nivel + 1, 'E');
  imprimir_vagas_rec(no->dir, nivel + 1, 'D');
  }

void imprimir_arvore_vagas(NoAVL *raiz) 
  {
  if (raiz == NULL) 
{   
    printf("  (nenhuma vaga livre)\n");
    return;
    }
  imprimir_vagas_rec(raiz, 0, 'R');
  }

void liberar_avl(NoAVL *raiz) 
  {
  if (raiz == NULL) return;
  liberar_avl(raiz->esq);
  liberar_avl(raiz->dir);
  free(raiz);
  }
