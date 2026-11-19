#include "Jogador.h"
#include <cmath>

using namespace std;

namespace Entidades 
{
    namespace Personagens 
    {
        Jogador::Jogador(int id_t, float pos_x, float pos_y, bool gravita, int vida) :
            Personagem(id_t, pos_x, pos_y, gravita, vida),
            pontos(0),
            poder(10)
        {
            velocidadesMaximas = sf::Vector2f(5.f, 15.f);

            const sf::Texture* pTex = sprite.getTexture();
            if (pTex) 
            {
                float escala = 2.0f; 
                sprite.setScale(escala, escala);
                corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
            }
        }

        Jogador::~Jogador() 
        {
        }

        void Jogador::setPoder(int pod) 
        {
            poder = pod;
        }

        const int Jogador::getPoder() const 
        {
            return poder;
        }

        void Jogador::mover() 
        {
            velocidade.x = 0.f;

           
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) 
                velocidade.x = -velocidadesMaximas.x;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) 
                velocidade.x = velocidadesMaximas.x;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) && noChao) 
            {
                velocidade.y = -12.f;
                noChao = false;
            }
            
            // Espelha o sprite horizontalmente conforme a direção do movimento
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

        void Jogador::atacar() 
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) 
            {
                // FAZER
            }
        }

        void Jogador::executar() 
        {
            mover();
            atacar();
            aplicarGravidade();

            x += velocidade.x;
            y += velocidade.y;

            sprite.setPosition(x, y);
            corpo.setPosition(x, y);
        }

        void Jogador::salvar() 
        {
            salvarDataBuffer();
            buffer << pontos << " " << poder << "\n";
        }

        void Jogador::operator+=(int valor) 
        {
            pontos += valor;
        }
    }
} 
