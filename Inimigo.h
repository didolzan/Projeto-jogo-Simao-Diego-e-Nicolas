#pragma once
#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        class Jogador;

        class Inimigo : public Personagem 
        {
        protected:
            int nivelMaldade;
            int valor;

            void salvarDataBuffer();

        public:
            Inimigo(bool atv = false, int vida = 1, int mal = 1, int val = 0);
            virtual ~Inimigo();
            virtual void executar() = 0;
            virtual void danificar(Jogador* p) = 0;
            virtual void salvar() = 0;
            virtual void mover() = 0;

            void perseguir(Jogador* pJ);
            const float fatorVelocidade(int maldadeBase) const;

            void setMaldade(int mal);
			const int getMaldade() const;
			void setValor(int val);
            const int getValor() const;
        };
    }
}