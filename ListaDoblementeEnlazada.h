#ifndef LISTADOBLEMENTEENLAZADA_H_INCLUDED
#define LISTADOBLEMENTEENLAZADA_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TODO_OK 0
#define SIN_MEMORIA 1
#define DUPLICADO 2
#define LISTA_VACIA 3
#define NO_EXISTE_ELEMENTO 4

#define MINIMO(a,b)     ((a) < (b) ? (a) : (b))

typedef struct sNodoD
{
    void* info;
    unsigned tamInfo;
    struct sNodoD* sig, *ant;
}tNodoD;

typedef tNodoD* tListaD;

void crearListaD(tListaD* pl);
int ponerOrdListaD(tListaD* pl, const void* pd, unsigned tam, int(*cmp)(const void*, const void*));
int sacarElemOrdListaD(tListaD* pl, void* pd, unsigned tam, int(*cmp)(const void*, const void*));

#endif // LISTADOBLEMENTEENLAZADA_H_INCLUDED
