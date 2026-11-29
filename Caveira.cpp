#include "Caveira.h"
#include "Jogador.h"

using namespace std;

namespace Entidades
{
    namespace Personagens
    {
        Caveira::Caveira(bool atv, int vida, int mal, int val) :
            Inimigo(atv, vida, mal, val),
            distPatrulha(((rand() % 250) + 150) / 1.f),
            distPercorrida(0.f)
        {
            carregarTextura(6);
            const sf::Texture* pTex = sprite.getTexture();
            if (pTex)
            {
                float escala = 1.5f;
                sprite.setScale(escala, escala);
                corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
            }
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
        void Caveira::salvarDataBuffer()
        {
            Inimigo::salvarDataBuffer();
            buffer << distPatrulha << ' ' << distPercorrida << ' ';
        }
        void Caveira::salvar()
        {
            salvarDataBuffer();
            ofstream arquivo("Saves/Caveira.txt", ios::app);
            arquivo << buffer.str() << endl;
        }

        void Caveira::danificar(Jogador* p)
        {
            if (p)
            {
                if (!p->emInvulnerabilidade())
                    p->operator-=(nivelMaldade);
            }
            else
                cout << "Ponteiro nulo para jogador em Caveira danificar." << endl;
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

        void Caveira::setDistPatrulha(float dist, float perc)
        {
            distPatrulha = dist;
            distPercorrida = perc;
        }

        const float Caveira::getDistPatrulha() const
        {
            return distPatrulha;
        }
    }
}