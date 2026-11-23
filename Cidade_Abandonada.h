#pragma once
#include "Fase.h"
namespace Fases
{
	class Fase_1 : public Fase
	{
	private:
		int maxLobos;
	protected:
		void criarInimigos();
		void criarObstaculos();
		void criarLobos();
		void criarTeias();
	public:
		Fase_1();
		Fase_1(Jogador* jogador, Jogador* jogador2 = NULL);
		~Fase_1();
		void setMaxLobos(int max);
		const int getMaxLobos() const;
	};
}