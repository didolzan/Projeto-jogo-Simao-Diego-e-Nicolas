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
            sf::Text textoVida;
            sf::Text textoNome;
            string nome;
            void salvarDataBuffer();

        public:
            Personagem(bool atv = false, int vida = 1);
            virtual ~Personagem();

            virtual void executar() = 0;
            virtual void salvar() = 0;
            virtual void mover() = 0;
            virtual void desenhar();

            void atualizarDirecaoSprite();
            void virarSprite(float dirX);
            void setNome(const string& n);
            void setNoChao(bool grounded);
            const bool getNoChao() const;
            void operator-=(int dano);
			void setNumVidas(int vida);
            const int getNumVidas() const;
        };
    }
}