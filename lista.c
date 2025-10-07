#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
/* coloque demais includes aqui */

/* ------------------- Nao altere estas structs ------------------------- */
struct nodo {
    int chave;
    struct nodo *prox;
};

struct lista {
    struct nodo *ini;
    struct nodo *ptr; /* ponteiro para algum nodo da lista (iterador) */
    int tamanho;

};
/* ---------------------------------------------------------------------- */

struct lista *lista_cria (){
    struct lista *l;
    l = malloc(sizeof(struct lista));
    if (!l)
        return NULL;

    l -> ini = NULL;
    l -> ptr = NULL;
    l -> tamanho = 0;

    return l;
}

void lista_destroi (struct lista **lista){
    if (lista && *lista){
        free(*lista);
        *lista = NULL;
    }
}

int lista_insere_inicio (struct lista *lista, int chave){
    struct nodo *n;
    n = malloc(sizeof(struct nodo));
    if(!n)
        return 0;

    n -> chave = chave;
    n -> prox = lista -> ini;

    lista -> ini = &n;
    lista -> tamanho++;

    return 1;

}

int lista_insere_fim (struct lista *lista, int chave){
    struct nodo *n;
    n = malloc (sizeof(struct nodo));
    if (!n)
        return 0;

    n -> chave = chave;
    n -> prox = NULL;

    struct nodo *fim;
    fim = lista -> ini;

    while (fim -> prox != NULL){
        fim = fim -> prox;  
    }

    fim -> prox = &n;

    return 1;
}

int lista_insere_ordenado (struct lista *lista, int chave){
}

int lista_remove_inicio (struct lista *lista, int *chave){
}

int lista_remove_fim (struct lista *lista, int *chave){
}

int lista_remove_ordenado (struct lista *lista, int chave){
}

int lista_vazia (struct lista *lista){
}

int lista_tamanho (struct lista *lista){
}

int lista_pertence (struct lista *lista, int chave){
}

void lista_inicia_iterador (struct lista *lista){
}

int lista_incrementa_iterador (struct lista *lista, int *chave){
}
