/*#include "Lista_Template.h"

// Elemento
template <class TL>
template <class TE>
Lista<TL>::Elemento<TE>::Elemento() :
    pProx(NULL), pinfo(NULL) 
{}

template <class TL>
template <class TE>
Lista<TL>::Elemento<TE>::~Elemento()
{}

template <class TL>
template <class TE>
void Lista<TL>::Elemento<TE>::setInfo(TE* p)
{
    pinfo = p;
}

template <class TL>
template <class TE>
void Lista<TL>::Elemento<TE>::setProx(typename Lista<TL>::template Elemento<TE>* pE)
{
    pProx = pE;
}

template <class TL>
template <class TE>
Lista<TL>::Elemento<TE>* Lista<TL>::Elemento<TE>::getProximo()
{
    return pProx;
}

template <class TL>
template <class TE>

TE* Lista<TL>::Elemento<TE>::getInfo()
{
    return pinfo;
}




// Lista

template <class TL>
Lista<TL>::Lista() : 
    pPrimeiro(NULL), pUltimo(NULL) 
{}

template <class TL>
Lista<TL>::~Lista() 
{
    limpar();
}

template <class TL>
void Lista<TL>::incluir(TL* p) 
{
    if (!p) 
    {
        return;
    }

    Elemento<TL>* novo = new Elemento<TL>();
    novo->setInfo(p);

    if (!pPrimeiro) 
    {
        pPrimeiro = novo;
        pUltimo = novo;
    }
    else 
    {
        pUltimo->setProx(novo);
        pUltimo = novo;
    }
}

template <class TL>
void Lista<TL>::limpar() 
{
    Elemento<TL>* pAux = pPrimeiro;

    while (pPrimeiro != NULL) 
    {
        pAux = pPrimeiro;
        pPrimeiro = pPrimeiro->getProximo();
        delete pAux;
    }

    pAux = NULL;
    pUltimo = NULL;
}

template <class TL>
Lista<TL>::Elemento<TL>* Lista<TL>::getPrimeiro()
{
    return pPrimeiro;
}

template <class TL>
Lista<TL>::Elemento<TL>* Lista<TL>::getUltimo()
{
    return pUltimo;
}

*/