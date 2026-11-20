#pragma once

#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        class Jogador : public Personagem 
        {
        private:
            int pontos;
            int poder;
            bool atacando;
            int cooldownAtaque;
            sf::RectangleShape areaAtaque;

        public:
            Jogador(int id_t = 1, float pos_x = 0, float pos_y = 0, bool gravita = true, int vida = 10);
            ~Jogador();

            void setPoder(int pod);
            const int getPoder() const;
			const int getPontos() const;
            const bool getAtacando() const;
            const sf::RectangleShape& getAreaAtaque() const;

            void executar() override;
            void salvar() override;
            void mover() override;
            void atacar();

            void operator+=(int valor);
        };
    }
}