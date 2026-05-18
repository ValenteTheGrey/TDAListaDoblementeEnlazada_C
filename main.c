#include <stdio.h>
#include <stdlib.h>
#include "ListaDoblementeEnlazada.h"

int cmpInt(const void* a, const void* b);

int main()
{
    printf("Hello world!\n");

    tListaD lista;

    crearListaD(&lista);

    for(int i = 1; i < 10; i++)
    {
        ponerOrdListaD(&lista, &i, sizeof(int), cmpInt);
    }


    int valorSacado = 5;

    sacarElemOrdListaD(&lista, &valorSacado, sizeof(int), cmpInt);


    return 0;
}


int cmpInt(const void* a, const void* b)
{
    return (*((int*)a) - *((int*)b));
}
