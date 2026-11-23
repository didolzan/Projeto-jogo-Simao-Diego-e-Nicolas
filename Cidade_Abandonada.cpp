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

	Fase_1::Fase_1(Jogador* jogador, Jogador* jogador2) :
		Fase(jogador, jogador2),
		maxLobos(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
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
		const int NUM_TEIAS = 3;
		const float POS_X[NUM_TEIAS] = {420, 640, 1020};
		const float PISO = 580;

		for (int i = 0; i < NUM_TEIAS; i++)
		{
			Teia* pTeia = new Teia();
			pTeia->setPosicao(POS_X[i], PISO - pTeia->getLado());
			lista_ents.incluir(pTeia);
			GC.incluirObstaculo(pTeia);
		}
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

