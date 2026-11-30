#pragma once

#include "Fase.h"
namespace Fases
{
	class Masmorra : public Fase
	{
	private:
		const int maxMagos;
		const int maxEspinhos;
	protected:
		void criarInimigos();
		void criarObstaculos();
		void criarMagos();
		void criarEspinhos();
	public:
		const int getMaxMagos() const;
		const int getMaxEspinhos() const;
		Masmorra();
		Masmorra(Jogador* jogador1, Jogador* jogador2, bool novo = true);
		~Masmorra();
	};
}