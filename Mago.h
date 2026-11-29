#pragma once
#include "Inimigo.h"
#include "Jogador.h"
#include "Magia.h"

namespace Fases
{
	class Fase;
}

using namespace Fases;

namespace Entidades
{
	namespace Personagens
	{
		class Mago : public Inimigo
		{
		protected:
			void salvarDataBuffer();
		private:
			short int forca;
			int cooldownMagia;
			const float distanciaIdeal;
			static const float raioDeteccao;
			Jogador* pJog1;
			Jogador* pJog2;
			Fase* pFase;
		public:
			Mago(bool atv = true, int vida = 0, int mal = 0, int val = 0, float dist = 0);
			~Mago();

			void executar();
			void danificar(Jogador* p);
			void mover();
			void salvar();
			Magia* lancarMagia();

			float calcularDistancia(Jogador* pJ);
			Jogador* getJogadorMaisProximo();

			void olharParaAlvo();

			void setForca(short int f);
			void setFase(Fase* pF);
			void setJogador1(Jogador* p);
			void setJogador2(Jogador* p);
			const short int getForca() const;
		};
	}
}