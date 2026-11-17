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

        public:
            Inimigo(int id_t = 0, float pos_x = 0, float pos_y = 0, bool gravita = true, int vida = 1, int mal = 1, int val = 1);
            virtual ~Inimigo();
            void salvarDataBuffer();
            virtual void executar() = 0;
            virtual void danificar(Jogador* p) = 0;
            virtual void salvar() = 0;
            virtual void mover() = 0;

            void perseguir(Jogador* pJ);

            void setMaldade(int mal);
			const int getMaldade() const;
			void setValor(int val);
            const int getValor() const;
        };
    }
}