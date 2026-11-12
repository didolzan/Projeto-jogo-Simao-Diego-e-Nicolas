#include "Lista_Entidades.h"   

ListaEntidades::ListaEntidades() :
	LE()
{}

ListaEntidades::~ListaEntidades() 
{
    limpar();
}

void ListaEntidades::incluir(Entidade* pE) 
{
    if (pE) {
        LE.incluir(pE);
    }
}

void ListaEntidades::percorrer() 
{
    Lista<Entidade>::Elemento<Entidade>* pAux = LE.getPrimeiro();
    Entidade* pEnt = NULL;

    while (pAux) {
        pEnt = pAux->getInfo();
        if (pEnt) {
            pEnt->executar();
        }
        pAux = pAux->getProximo();
    }
}

void ListaEntidades::limpar() 
{
    LE.limpar();
}