#pragma once

#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        class Jogador : public Personagem 
        {
        protected:
            void salvarDataBuffer();
        private:
            int pontos;
            int poder;
            bool atacando;
            int cooldownAtaque;
            int tempoKnockback;
            int tempoInvulneravel;
            const int maxVidas;
            sf::RectangleShape areaAtaque;
            sf::Keyboard::Key teclaEsq;
            sf::Keyboard::Key teclaDir;
            sf::Keyboard::Key teclaPular;
            sf::Keyboard::Key teclaAtacar;
        public:
            Jogador(bool atv = true, int vida = 20);
            ~Jogador();

            void setPoder(int pod);
            void setTeclas(sf::Keyboard::Key Esq, sf::Keyboard::Key Dir, sf::Keyboard::Key Pular, sf::Keyboard::Key Atacar);
            void zerarPontos();
            void restaurarVidas();
            const int getPoder() const;
			const int getPontos() const;
            const bool getAtacando() const;
            const int getMaxVidas();
            const sf::RectangleShape& getAreaAtaque() const;

            void executar();
            void salvar();
            void mover();
            void atacar();
            void aplicarKnockback(float vx, float vy);
            const bool emKnockback() const;
            const bool emInvulnerabilidade() const;

            void operator+=(int valor);
        };
    }
}