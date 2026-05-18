#include "ListaDoblementeEnlazada.h"

void crearListaD(tListaD* pl)
{
    *pl = NULL;
}

int ponerOrdListaD(tListaD* pl, const void* pd, unsigned tam, int(*cmp)(const void*, const void*))
{
    tNodoD* auxSig = *pl;
    tNodoD* auxAnt = auxSig ? auxSig->ant : NULL;
    tNodoD* nue;

    while(auxSig && (cmp(pd, auxSig->info) > 0))
    {
        auxAnt = auxSig;
        auxSig = auxSig->sig;
    }

    while(auxAnt && (cmp(pd, auxAnt->info) < 0))
    {
        auxSig = auxAnt;
        auxAnt = auxAnt->ant;
    }

    if((auxSig && (cmp(pd, auxSig->info) == 0)) || (auxAnt && (cmp(pd, auxAnt->info) == 0)))
    {
        return DUPLICADO;
    }

    nue = (tNodoD*)malloc(sizeof(tNodoD));
    if(!nue)
        return SIN_MEMORIA;

    nue->info = malloc(tam);
    if(!nue->info)
    {
        free(nue);
        return SIN_MEMORIA;
    }

    nue->tamInfo = tam;
    memcpy(nue->info, pd, tam);

    nue->sig = auxSig;
    nue->ant = auxAnt;
    if(auxSig)
        auxSig->ant = nue;
    if(auxAnt)
        auxAnt->sig = nue;

    *pl = nue;

    return TODO_OK;

}

int sacarElemOrdListaD(tListaD* pl, void* pd, unsigned tam, int(*cmp)(const void*, const void*))
{
    tNodoD* elim,
          * auxSig = *pl,
          * auxAnt = auxSig ? auxSig->ant : NULL;

    if(!*pl)
        return LISTA_VACIA;


    while(auxSig && (cmp(pd, auxSig->info) > 0))
    {
        auxAnt = auxSig;
        auxSig = auxSig->sig;
    }

    while(auxAnt && (cmp(pd, auxAnt->info) < 0))
    {
        auxSig = auxAnt;
        auxAnt = auxAnt->ant;
    }

    if(!(auxSig && (cmp(pd, auxSig->info) == 0)) && !(auxAnt && (cmp(pd, auxAnt->info) == 0)))
    {
        return NO_EXISTE_ELEMENTO;
    }

    //Lo encontramos como auxSig
    if(auxSig && (cmp(pd, auxSig->info) == 0))
    {
        memcpy(pd, auxSig->info, MINIMO(auxSig->tamInfo, tam));
        elim = auxSig;
        if(auxAnt)
            auxAnt->sig = elim->sig;
        if(elim->sig)
            elim->sig->ant = elim->ant;

        free(elim->info);
        free(elim);
    }

    //Lo encontramos como auxAnt
    if(auxAnt && (cmp(pd, auxAnt->info) == 0))
    {
        memcpy(pd, auxAnt->info, MINIMO(auxAnt->tamInfo, tam));
        elim = auxAnt;
        if(auxSig)
            auxSig->ant = elim->ant;
        if(elim->ant)
            elim->ant->sig = elim->sig;

        free(elim->info);
        free(elim);
    }

    return TODO_OK;
}
