#pragma once
#include "Inimigo.h"
#include "Jogador.h"


namespace Entidades
{
	namespace Personagens
	{
		class Lobo : public Inimigo
		{
		protected:
			void salvarDataBuffer();
		private:
			const float tamanho;
			static const float raioDeteccao;
			int cooldownInvestida;
			bool emInvestida;
			Jogador* pJog1;
			Jogador* pJog2;

		public:
			Lobo(bool atv = true, int vida = 1, int mal = 1, int val = 3, float tam = 0);
			~Lobo();
			void executar();
			void danificar(Jogador* p);
			void salvar();
			void mover();
			void darInvestida();

			float calcularDistancia(Jogador* pJ);
			Jogador* getJogadorMaisProximo();

			const float getTamanho();
			void setJogador1(Jogador* p);
			void setJogador2(Jogador* p);
		};
	}
}