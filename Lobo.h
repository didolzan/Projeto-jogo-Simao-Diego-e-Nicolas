#pragma once
#include "Inimigo.h"
#include "Jogador.h"


namespace Entidades
{
	namespace Personagens
	{
		class Lobo : public Inimigo
		{
		private:
			const float tamanho;
			static const float raioDeteccao;
			int cooldownInvestida;
			bool emInvestida;
			static Jogador* pJog;

		public:
			Lobo(int id_t = 7, float pos_x = 0, float pos_y = 0, int vida = 1, bool atv = true, int mal = 1, int val = 3, float tam = 1.0f);
			~Lobo();
			void executar();
			void danificar(Jogador* p);
			void salvar();
			void mover();
			void darInvestida();

			const float getTamanho();
			static void setJogador(Jogador* p);
		};
	}
}