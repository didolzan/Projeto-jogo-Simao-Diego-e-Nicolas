#pragma once
#include "Obstaculo.h"

namespace Entidades
{
	namespace Obstaculos
	{
		class Teia : public Obstaculo
		{
		private:
			static const float lado;
			static const float fatorHorizontal;
			static const float fatorVertical;

		public:
			Teia(int identificacao = 4, float pos_x = 0, float pos_y = 0, bool d = false, bool sol = false, bool atv = true);
			~Teia();
			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);
			void mover();

			const float getLado();
		};
	}
}