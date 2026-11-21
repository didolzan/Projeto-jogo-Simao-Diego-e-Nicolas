#include "Fase.h"
#include <cstddef>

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
		lista_ents.percorrerExecutar();
		GC.executar();
		lista_ents.percorrerDesenhar();
	}

	void Fase::criarCaveiras()
	{
		Caveira* pCaveira = new Caveira();
		pCaveira->setPosicao(700.f, 500.f);
		pCaveira->setDistPatrulha(200.f);
		GC.incluirInimigo(pCaveira);
		lista_ents.incluir(pCaveira);
	}

	void Fase::criarPlataformas()
	{
		Plataforma* pPlat = new Plataforma();
		lista_ents.incluir(pPlat);
		GC.incluirObstaculo(pPlat);
	}

	void Fase::criarCenario()
	{
		const float LARGURA_J = 1280;
		const float ALTURA_J = 720;
		const float PISO = 580;
		chao.setSize(sf::Vector2f(LARGURA_J, ALTURA_J - PISO));
		chao.setPosition(0, PISO);
		chao.setFillColor(sf::Color::White);

		GC.setChao(&chao);
	}

	void Fase::desenharCenario()
	{
		if (pGG)
			pGG->desenharElemento(chao);
	}
}