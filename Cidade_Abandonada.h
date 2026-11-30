#pragma once
#include "Fase.h"
namespace Fases
{
	class Cidade_Abandonada : public Fase
	{
	private:
		const int maxLobos;
		const int maxTeias;
	protected:
		void criarInimigos();
		void criarObstaculos();
		void criarLobos();
		void criarTeias();
	public:
		Cidade_Abandonada();
		Cidade_Abandonada(Jogador* jogador, Jogador* jogador2 = NULL, bool novo = true);
		~Cidade_Abandonada();
		const int getMaxTeias() const;
		const int getMaxLobos() const;
	};
}