/*
Classe baseada nos materiais de apoio disponibilizados pelo professor: Prof. Dr. Jean M. Simão
*/

#pragma once
#include <iostream>
#include <cstddef>
using namespace std;
namespace Listas
{
    template <class TL>
    class Lista 
    {
    public:

        template <class TE>
        class Elemento 
        {
        private:
            Elemento<TE>* pProx;
            TE* pinfo;
        public:
            Elemento();
            ~Elemento();
            void setInfo(TE* p);
            void setProx(Elemento<TE>* pE);
            Elemento<TE>* getProximo();
            TE* getInfo();
        };
    private:
        Elemento<TL>* pPrimeiro;
        Elemento<TL>* pUltimo;

    public:
        Lista();
        ~Lista();

        void incluir(TL* p);
        void remover(TL* p);
        void limpar();

        Elemento<TL>* getPrimeiro();
        Elemento<TL>* getUltimo();
    };


    // Lista

    template <class TL>
    Lista<TL>::Lista() :
        pPrimeiro(NULL), pUltimo(NULL)
    {
    }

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
    void Lista<TL>::remover(TL* p)
    {
        if (!p)
        {
            cout << "ponteiro nulo em remover de Lista Template" << endl;
            return;
        }
        else if (!pPrimeiro)
        {
            cout << "Lista vazia em remover de Lista Template" << endl;
            return;
        }

        Elemento<TL>* pAux = pPrimeiro;
        Elemento<TL>* pAnt = NULL;

        while (pAux != NULL && pAux->getInfo() != p)
        {
            pAnt = pAux;
            pAux = pAux->getProximo();
        }

        if (pAux == NULL)
        {
            cout << "Elemento nao encontrado em remover de Lista Template" << endl;
            return;
        }

        if (pAux == pPrimeiro)
        {
            pPrimeiro = pPrimeiro->getProximo();
            if (pAux == pUltimo)
                pUltimo = NULL;
        }
        else
        {
            pAnt->setProx(pAux->getProximo());
            if (pAux == pUltimo)
                pUltimo = pAnt;
        }

        delete pAux;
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

    // Elemento
    template <class TL>
    template <class TE>
    Lista<TL>::Elemento<TE>::Elemento() :
        pProx(NULL), pinfo(NULL)
    {
    }

    template <class TL>
    template <class TE>
    Lista<TL>::Elemento<TE>::~Elemento()
    {
    }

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
}