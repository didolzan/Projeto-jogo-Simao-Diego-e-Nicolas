#pragma once
#include "Entidade.h"

namespace Entidades 
{
    namespace Personagens 
    {
        class Personagem : public Entidade 
        {
        protected:
            int numVidas;
            bool noChao;

        public:
            Personagem(int id_t = 0, bool atv = false, int vida = 1);
            virtual ~Personagem();

            void salvarDataBuffer();
            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void mover() = 0;

            void setNoChao(bool grounded);
            const bool getNoChao() const;
            void operator-=(int dano);
			void setVida(int vida);
            const int getNumVidas() const;
        };
    }
}