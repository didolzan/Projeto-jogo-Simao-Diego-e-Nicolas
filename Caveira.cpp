#include "Caveira.h"
#include "Jogador.h"
#include <cmath>

using namespace std;

namespace Entidades
{
    namespace Personagens
    {
        Caveira::Caveira(int id_t, float pos_x, float pos_y, int vida, bool atv, int mal, int val, float dist) :
            Inimigo(id_t, pos_x, pos_y, vida, atv, mal, val),
            distPatrulha(dist),
            distPercorrida(0.f)
        {
            velocidadesMaximas = sf::Vector2f(2.f, 15.f);
            velocidade.x = velocidadesMaximas.x;
        }

        Caveira::~Caveira()
        {
        }

        void Caveira::executar()    
        {
            mover();
            aplicarGravidade();

            sprite.setPosition(x, y);
            corpo.setPosition(x, y);
        }

        void Caveira::salvar()
        {
            //FAZER
        }

        void Caveira::danificar(Jogador* p)
        {
            if (p)
			p->operator-=(nivelMaldade);
        }

        void Caveira::mover()
        {
            x += velocidade.x;
            y += velocidade.y;

            distPercorrida += abs(velocidade.x);

            if (distPercorrida >= distPatrulha) 
            {
                inverterDirecao();
                distPercorrida = 0.f;
            }

            sf::Vector2f escalaAtual = sprite.getScale();
            float absEscalaX = abs(escalaAtual.x);
            float larguraLocal = sprite.getLocalBounds().width;

            if (velocidade.x > 0.f)
            {
                sprite.setOrigin(0.f, 0.f);
                sprite.setScale(absEscalaX, escalaAtual.y);
            }
            else if (velocidade.x < 0.f)
            {
                sprite.setOrigin(larguraLocal, 0.f);
                sprite.setScale(-absEscalaX, escalaAtual.y);
            }
        }

        void Caveira::inverterDirecao()
        {
            velocidade.x = -velocidade.x;
        }

        void Caveira::setDistPatrulha(float dist)
        {
            distPatrulha = dist;
            distPercorrida = 0.f;
        }

        const float Caveira::getDistPatrulha() const
        {
            return distPatrulha;
        }
    }
}