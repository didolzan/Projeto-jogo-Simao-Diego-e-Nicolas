#include "Jogador.h"
#include <cmath>

using namespace std;

namespace Entidades 
{
    namespace Personagens 
    {
        Jogador::Jogador(int id_t, float pos_x, float pos_y, int vida, bool atv) :
            Personagem(id_t, pos_x, pos_y, vida, atv),
            pontos(0),
            poder(10),
			atacando(false),
            cooldownAtaque(25)
        {
            velocidadesMaximas = sf::Vector2f(5.f, 15.f);

            const sf::Texture* pTex = sprite.getTexture();
            if (pTex) 
            {
                float escala = 2.0f; 
                sprite.setScale(escala, escala);
                corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
            }
            areaAtaque.setSize(sf::Vector2f(90.f, corpo.getSize().y));
        }

        Jogador::~Jogador() 
        {
        }

        void Jogador::setPoder(int pod) 
        {
            poder = pod;
        }

        const bool Jogador::getAtacando() const
        {
            return atacando;
        }

        const sf::RectangleShape& Jogador::getAreaAtaque() const
        {
            return areaAtaque;
        }

        const int Jogador::getPoder() const 
        {
            return poder;
        }

		const int Jogador::getPontos() const
		{
			return pontos;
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
                velocidade.y = -18.f;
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
            atacando = false;

            if (cooldownAtaque > 0)
            {
                cooldownAtaque--;
                return;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
            {
                atacando = true;
                cooldownAtaque = 25;
            }
        }

        void Jogador::executar() 
        {
            mover();
            atacar();
            aplicarGravidade();

			noChao = false;

            x += velocidade.x;
            y += velocidade.y;

            sprite.setPosition(x, y);
            corpo.setPosition(x, y);
            

            if (sprite.getScale().x >= 0.f)
                areaAtaque.setPosition(x + corpo.getSize().x, y);
            else
                areaAtaque.setPosition(x - areaAtaque.getSize().x, y);
        }

        void Jogador::salvar() 
        {
            //FAZER
        }

        void Jogador::operator+=(int valor) 
        {
            pontos += valor;
        }
    }
} 
