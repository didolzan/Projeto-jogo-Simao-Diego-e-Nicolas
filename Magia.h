#pragma once
#include "Entidade.h"
#include "Jogador.h"

using namespace Entidades::Personagens;

namespace Entidades
{
	class Magia : public Entidade
	{
	protected:
		int dano;
		const float velocidadeBase;
		void salvarDataBuffer();
	public:
		Magia(bool atv = true);
		~Magia();

		void executar();
		void salvar();
		void danificar(Jogador* pJ);

		void setDano(int d);
		const int getDano() const;
		const float getVelocidadeBase();
	};
}