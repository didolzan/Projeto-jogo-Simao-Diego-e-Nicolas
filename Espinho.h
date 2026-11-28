#pragma once
#include "Obstaculo.h"
#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		class Espinho : public Obstaculo
		{
		protected:
			void salvarDataBuffer();
		private:
			short int danosidade;
			Plataforma* pPlataforma;
		public:
			Espinho(bool atv = true, bool sol = false, short int dde = 1);
			~Espinho();

			void executar();
			void salvar();
			void obstaculizar(Jogador* pJ);

			void setPlataforma(Plataforma* pPlat);
			const short int getDanosidade() const;
		};
	}
}