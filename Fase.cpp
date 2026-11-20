#include "Fase.h"
#include <cstddef>
using namespace Entidades::Personagens;

namespace Fases
{
	Fase::Fase() :
		lista_ents(), Ente(), GC()
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador) :
		lista_ents(), Ente(), GC()
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
		lista_ents.incluir(jogador);
		GC.setJogador(jogador);
	}

		Fase::~Fase()
	{
	}

	void Fase::executar()
	{
		desenharCenario();
		lista_ents.percorrer();
		GC.executar();
		if (pCaveira->getY() >= 500.f)
		{
			pCaveira->setPosicao(pCaveira->getX(), 500.f);
			pCaveira->setNoChao(true);
		}
		
	}

	void Fase::criarCaveiras()
	{
		pCaveira = new Caveira();
		pCaveira->setPosicao(700.f, 500.f);
		pCaveira->setDistPatrulha(200.f);
		GC.incluirInimigo(pCaveira);
		lista_ents.incluir(pCaveira);
	}

	void Fase::criarPlataformas()
	{
		//FAZER
	}

	void Fase::criarCenario()
	{
		const float LARGURA_J = 1280;
		const float ALTURA_J = 720;
		const float PISO = 547; //Perdão, mas é a altura da escala arbitrária do tamanho do sprite do player, depois é so arrumar os valores aqui e no GC
		chao.setSize(sf::Vector2f(LARGURA_J, ALTURA_J - PISO));
		chao.setPosition(0, PISO);
		chao.setFillColor(sf::Color::White);
	}

	void Fase::desenharCenario()
	{
		if (pGG)
			pGG->desenharElemento(chao);
	}
}