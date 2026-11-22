#pragma once
#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		class Bloco : public Obstaculo
		{
		private:
			float lado;
			bool noChao;
		public:
			Bloco(int identificacao = 4, int pos_x = 0, int pos_y = 0, bool d = false, bool atv = true, float l = 20.0f);
			~Bloco();
			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);
			void mover();

			void setNoChao(bool grounded);
			const bool getNoChao() const;
			void setLado(float l);
			const float getLado() const;
		};
	}
}