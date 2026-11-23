#include "Cidade_Abandonada.h"

namespace Fases
{
	Fase_1::Fase_1() :
		Fase(),
		maxLobos(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
	}

	Fase_1::Fase_1(Jogador* jogador) :
		Fase(jogador),
		maxLobos(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
		GC.setJogador(jogador);
	}
	Fase_1::~Fase_1()
	{
	}

	void Fase_1::criarInimigos()
	{
		criarLobos();
	}

	void Fase_1::criarObstaculos()
	{
		criarTeias();
	}

	void Fase_1::criarTeias()
	{
		Teia* pTeia = new Teia();
		
		pTeia->setPosicao(420.f, 580.f - pTeia->getLado());

		lista_ents.incluir(pTeia);
		GC.incluirObstaculo(pTeia);
	}

	void Fase_1::criarLobos()
	{
		Lobo* pLobo = new Lobo();
		pLobo->setPosicao(800.f, 500.f);
		lista_ents.incluir(pLobo);
		GC.incluirInimigo(pLobo);
	}
	void Fase_1::setMaxLobos(int max)
	{
		maxLobos = max;
	}
	const int Fase_1::getMaxLobos() const
	{
		return maxLobos;
	}
}	

