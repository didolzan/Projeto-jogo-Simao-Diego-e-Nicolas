#pragma once
#include "Obstaculo.h"
#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		class Teia : public Obstaculo
		{
		private:
			static const float lado;
			float fatorHorizontal;
			float fatorVertical;
			bool jogadorNaTeia;
			Plataforma* pPlataforma;

		public:
			Teia(int identificacao = 4, bool atv = true, bool sol = false);
			~Teia();
			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);

			void setPlataforma(Plataforma* pPlat);
			const float getLado();
		};
	}
}