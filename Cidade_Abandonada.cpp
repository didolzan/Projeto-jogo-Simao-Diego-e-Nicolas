#include "Cidade_Abandonada.h"

namespace Fases
{
	Fase_1::Fase_1() :
		Fase(),
		maxLobos(5)
	{
		criarInimigos();
		criarObstaculos();
	}

	Fase_1::Fase_1(Jogador* jogador) :
		Fase(jogador),
		maxLobos(5)
	{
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
		criarBlocos();
	}

	void Fase_1::criarBlocos()
	{
		//FAZER
	}

	void Fase_1::criarLobos()
	{
		//FAZER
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

