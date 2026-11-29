#include "Lista_Entidades.h"   
#include "Jogador.h"
using namespace Entidades::Personagens;

namespace Listas
{
    Lista_Entidades::Lista_Entidades() :
        LE()
    {
        limpar();
    }

    Lista_Entidades::~Lista_Entidades()
    {
        limpar();
    }

    void Lista_Entidades::incluir(Entidade* pE)
    {
        if (pE)
            LE.incluir(pE);
    }

    void Lista_Entidades::remover(Entidade* pE)
    {
        if (pE)
            LE.remover(pE);
    }

    void Lista_Entidades::percorrerExecutar()
    {
        Lista<Entidade>::Elemento<Entidade>* pAux = LE.getPrimeiro();
        Entidade* pEnt = NULL;

        while (pAux)
        {
            pEnt = pAux->getInfo();
            if (pEnt)
                pEnt->executar();
            pAux = pAux->getProximo();
        }
    }

	void Lista_Entidades::percorrerDesenhar()
	{
		Lista<Entidade>::Elemento<Entidade>* pAux = LE.getPrimeiro();
		Entidade* pEnt = NULL;
		while (pAux)
		{
			pEnt = pAux->getInfo();
            pAux = pAux->getProximo();
            if (pEnt)
            {
                if (!pEnt->getAtivo())
                {
                    remover(pEnt);
                    delete pEnt;
                }
                else
                {
                    Jogador* pJog = dynamic_cast<Jogador*>(pEnt);
                    if (pJog == NULL || pJog->getNumVidas()>0)
                        pEnt->desenhar();
                }
            }
		}
	}

    void Lista_Entidades::percorrerSalvar()
    {
        Lista<Entidade>::Elemento<Entidade>* pAux = LE.getPrimeiro();
        Entidade* pEnt = NULL;

        while (pAux)
        {
            pEnt = pAux->getInfo();
            if (pEnt && pEnt->getAtivo())
                pEnt->salvar();
            pAux = pAux->getProximo();
        }
    }

    void Lista_Entidades::limpar()
    {
        Lista<Entidade>::Elemento<Entidade>* pAux = LE.getPrimeiro();
        Entidade* pEnt = NULL;

        while (pAux)
        {
            pEnt = pAux->getInfo();
            if (pEnt && dynamic_cast<Jogador*>(pEnt) == NULL)
            {
                delete pEnt;
            }
            pAux = pAux->getProximo();
        }

        LE.limpar();
    }
}