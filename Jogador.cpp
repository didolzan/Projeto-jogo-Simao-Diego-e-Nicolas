#include "Jogador.h"


using namespace std;

namespace Entidades 
{
    namespace Personagens 
    {
        Jogador::Jogador(bool atv, int vida) :
            Personagem(atv, vida),
            pontos(0),
            poder(10),
			atacando(false),
            cooldownAtaque(25),
			tempoKnockback(0),
            tempoInvulneravel(0),
            maxVidas(vida),
            teclaEsq(sf::Keyboard::A),
            teclaDir(sf::Keyboard::D),
            teclaPular(sf::Keyboard::W),
            teclaAtacar(sf::Keyboard::Space)
        {
            carregarTextura(1);
            velocidadesMaximas = sf::Vector2f(6.f, 15.f);

            const sf::Texture* pTex = sprite.getTexture();
            if (pTex) 
            {
                float escala = 3.0f; 
                sprite.setScale(escala, escala);
                corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
            }
            areaAtaque.setSize(sf::Vector2f(100.f, corpo.getSize().y));
        }

        Jogador::~Jogador() 
        {
        }

        void Jogador::salvarDataBuffer()
        {
            Personagem::salvarDataBuffer();
            buffer << pontos << ' ' << poder << ' ' << cooldownAtaque << ' ' << tempoKnockback << ' ';
        }

        void Jogador::setPoder(int pod) 
        {
            poder = pod;
        }

        void Jogador::setTeclas(sf::Keyboard::Key Esq, sf::Keyboard::Key Dir, sf::Keyboard::Key Pular, sf::Keyboard::Key Atacar)
        {
            teclaEsq = Esq;
            teclaDir = Dir;
            teclaPular = Pular;
            teclaAtacar = Atacar;
        }

        void Jogador::zerarPontos()
        {
            pontos = 0;
        }

        void Jogador::restaurarVidas()
        {
            setVida(maxVidas);
        }

        const bool Jogador::getAtacando() const
        {
            return atacando;
        }

        const int Jogador::getMaxVidas()
        {
            return maxVidas;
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
            if (tempoKnockback > 0)
            {
                tempoKnockback--;
                velocidade.x *= 0.92f; // Desacelera gradualmente o empurrão
                return;
            }
            
            velocidade.x = 0.f;
           
            if (sf::Keyboard::isKeyPressed(teclaEsq)) 
                velocidade.x = -velocidadesMaximas.x;
            if (sf::Keyboard::isKeyPressed(teclaDir)) 
                velocidade.x = velocidadesMaximas.x;
            if (sf::Keyboard::isKeyPressed(teclaPular) && noChao) 
            {
                velocidade.y = -22.f;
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
            if (sf::Keyboard::isKeyPressed(teclaAtacar))
            {
                atacando = true;
                cooldownAtaque = 25;
            }
        }

        void Jogador::executar() 
        {
            if (tempoInvulneravel > 0)
            {
                tempoInvulneravel--;
                sf::Color cor = sprite.getColor();
                cor.a = (tempoInvulneravel % 6 < 3) ? 100 : 255;
                sprite.setColor(cor);
            }
            else
            {
                sprite.setColor(sf::Color::White);
            }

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
            salvarDataBuffer();
            ofstream arquivo("Saves/Jogador.txt", ios::app);
            arquivo << buffer.str() << endl;
        }

        void Jogador::aplicarKnockback(float vx, float vy)
        {
            velocidade.x = vx;
            velocidade.y = vy;
            noChao = false;
            tempoKnockback = 18;
            tempoInvulneravel = 45;
        }

        const bool Jogador::emKnockback() const
        {
            return (tempoKnockback > 0);
        }

        const bool Jogador::emInvulnerabilidade() const
        {
            return (tempoInvulneravel > 0);
        }

        void Jogador::operator+=(int valor) 
        {
            pontos += valor;
        }
    }
} 
