#include "Fase.h"
#include <cstddef>
using namespace Entidades::Personagens;

namespace Fases
{
	Fase::Fase() :
		/*lista_ents() */ Ente(), GC(), pCaveira(NULL) 
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador) :
		//lista_ents(),
			Ente(), GC(), pCaveira (NULL)
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
		GC.setJogador(jogador);
	}

		Fase::~Fase()
	{
			delete pCaveira;
	}

	void Fase::executar()
	{
		// lista_ents.percorrer(); 
		pCaveira->executar();
		GC.executar();
		if (pCaveira->getY() >= 500.f)
		{
			pCaveira->setPosicao(pCaveira->getX(), 500.f);
			pCaveira->setNoChao(true);
		}
		//pCaveira->desenhar(); // problemas com o GC, depois vou verificar melhor
		
	}

	void Fase::criarCaveiras()
	{
		pCaveira = new Caveira();
		pCaveira->setPosicao(700.f, 500.f);
		pCaveira->setDistPatrulha(200.f);
		GC.incluirInimigo(pCaveira);
	}

	void Fase::criarPlataformas()
	{
		//FAZER
	}

	void Fase::criarCenario()
	{
		//FAZER
	}
	Caveira* Fase::getPCaveira()
	{
		return pCaveira;
	}
}