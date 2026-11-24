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
			bool jogadorNaTeia;

		public:
			Teia(int identificacao = 4, bool atv = true, bool d = false, bool sol = false);
			~Teia();
			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);

			const float getLado();
		};
	}
}