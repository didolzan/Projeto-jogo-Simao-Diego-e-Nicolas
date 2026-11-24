#include "Cidade_Abandonada.h"
using namespace Entidades::Personagens;
namespace Fases
{
	Cidade_Abandonada::Cidade_Abandonada() :
		Fase(),
		maxLobos(5),
		maxTeias(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
	}

	Cidade_Abandonada::Cidade_Abandonada(Jogador* jogador, Jogador* jogador2) :
		Fase(jogador, jogador2),
		maxLobos(5),
		maxTeias(5)
	{
		configurarFundo(10);
		criarInimigos();
		criarObstaculos();
	}
	Cidade_Abandonada::~Cidade_Abandonada()
	{
	}

	void Cidade_Abandonada::criarInimigos()
	{
		criarLobos();
	}

	void Cidade_Abandonada::criarObstaculos()
	{
		criarTeias();
	}

	void Cidade_Abandonada::criarTeias()
	{
		const int MIN_TEIAS = 3;
		const int NUM_TEIAS = rand() % 3 + MIN_TEIAS;
		const float POS_X[5] = {420, 640, 1020};
		const float PISO = 580;

		for (int i = 0; i < NUM_TEIAS; i++)
		{
			Teia* pTeia = new Teia();
			pTeia->setPosicao(POS_X[i], PISO - pTeia->getLado());
			lista_ents.incluir(pTeia);
			GC.incluirObstaculo(pTeia);
		}
	}

	void Cidade_Abandonada::criarLobos()
	{
		const int MIN_LOBOS = 3;
		const int NUM_LOBOS = rand() % 3 + MIN_LOBOS;
		const float POS_X[5] = {500, 740, 1150, 680, 850};
		const float PISO = 500;

		for (int i = 0; i < NUM_LOBOS; i++)
		{
		
			Lobo* pLobo = new Lobo();
			pLobo->setPosicao(POS_X[i], 500);
			pLobo->setJogador1(pJog1);
			pLobo->setJogador2(pJog2);
			lista_ents.incluir(pLobo);
			GC.incluirInimigo(pLobo);
		}
		
	}
	
	const int Cidade_Abandonada::getMaxLobos() const
	{
		return maxLobos;
	}

	const int Cidade_Abandonada::getMaxTeias() const
	{
		return maxTeias;
	}

}	

