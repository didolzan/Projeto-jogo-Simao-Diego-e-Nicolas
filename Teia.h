#pragma once
#include "Obstaculo.h"
#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		class Teia : public Obstaculo
		{
		protected:
			void salvarDataBuffer();
		private:
			static const float lado;
			float fatorHorizontal;
			float fatorVertical;
			bool jogadorNaTeia;
			Plataforma* pPlataforma;

		public:
			Teia(bool atv = true, bool sol = false, float fh = 0, float fv = 0);
			~Teia();
			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);

			void setPlataforma(Plataforma* pPlat);
			const float getLado();
		};
	}
}