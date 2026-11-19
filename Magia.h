#pragma once
#include "Entidade.h"

namespace Entidades
{
	class Magia : public Entidade
	{
	protected:
		int dano;
		float alcance;
		float tempoDeVida;
		float tempoDecorrido;
	public:
		Magia(int id_t = 0, float pos_x = 0, float pos_y = 0, bool gravita = true, int dano_t = 0, float alcance_t = 0, float tempoDeVida_t = 0);
		~Magia();
		void executar();
		void salvar();
	};
}