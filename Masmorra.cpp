#include "Masmorra.h"
namespace Fases
{
	
	Masmorra::Masmorra() :
		Fase(),
		maxMagos(5),
		maxEspinhos(5)
	{
		configurarFundo(11);
		criarInimigos();
		criarObstaculos();
	}

	Masmorra::Masmorra(Jogador* jogador, Jogador* jogador2) :
		Fase(jogador, jogador2),
		maxMagos(5),
		maxEspinhos(5)
	{
		configurarFundo(11);
		criarInimigos();
		criarObstaculos();
	}

	Masmorra::~Masmorra()
	{
	}

	void Masmorra::criarInimigos()
	{
		criarMagos();
	}

	void Masmorra::criarObstaculos()
	{
		criarEspinhos();
	}

	void Masmorra::criarMagos()
	{
		//FAZER
	}

	void Masmorra::criarEspinhos()
	{
		//FAZER
	}

	void Masmorra::criarProjeteis()
	{
		//FAZER
	}

	const int Masmorra::getMaxMagos() const
	{
		return maxMagos;
	}
	const int Masmorra::getMaxEspinhos() const
	{
		return maxEspinhos;
	}
}
