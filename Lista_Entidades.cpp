#include "Lista_Entidades.h"   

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
			if (pEnt)
				pEnt->desenhar();
			pAux = pAux->getProximo();
		}
	}

    void Lista_Entidades::limpar()
    {
        LE.limpar();
    }
}