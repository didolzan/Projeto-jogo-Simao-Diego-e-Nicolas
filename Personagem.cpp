#include "Personagem.h"

namespace Entidades 
{
    namespace Personagens 
    {
        Personagem::Personagem(bool atv, int vida) :
            Entidade(atv),
            numVidas(vida),
            noChao(false), 
            textoVida(),
            nome(""),
            textoNome()
        {
            if (pGG && pGG->getFonte())
            {
                textoVida.setFont(*(pGG->getFonte())); // vida
                textoVida.setCharacterSize(18);
                textoVida.setFillColor(sf::Color::White);
                textoVida.setOutlineColor(sf::Color::Black);
                textoVida.setOutlineThickness(1.5f);

                textoNome.setFont(*(pGG->getFonte())); // nome
                textoNome.setCharacterSize(16);
                textoNome.setFillColor(sf::Color::Yellow);
                textoNome.setOutlineColor(sf::Color::Black);
                textoNome.setOutlineThickness(1.5f);
            }
        }

        Personagem::~Personagem() 
        {
        }

        void Personagem::desenhar()
        {
            Ente::desenhar();

            if (pGG && textoVida.getFont() && numVidas > 0)
            {
                ostringstream ss;
                ss << numVidas;
                textoVida.setString(ss.str());

                // Centraliza horizontalmente em relação ao corpo e posiciona 8px acima da cabeça
                sf::FloatRect bounds = textoVida.getLocalBounds();
                float posX = x + (corpo.getSize().x - bounds.width) / 2.f - bounds.left;
                float posY = y - bounds.height - bounds.top - 8.f;

                textoVida.setPosition(posX, posY);
                pGG->desenharElemento(textoVida);

                if (pGG && !nome.empty()) // so chama para jogadores
                {
                    textoNome.setString(nome);
                    sf::FloatRect boundsNome = textoNome.getLocalBounds();
                    float posXNome = x + (corpo.getSize().x - boundsNome.width) / 2.f - boundsNome.left;
                    float posYNome = posY + bounds.top - 5.f - boundsNome.height - boundsNome.top;

                    textoNome.setPosition(posXNome, posYNome);
                    pGG->desenharElemento(textoNome);
                }
            }
        }

        void Personagem::atualizarDirecaoSprite()
        {
            virarSprite(velocidade.x);
        }

        void Personagem::virarSprite(float dirX)
        {
            sf::Vector2f escalaAtual = sprite.getScale();
            float absEscalaX = abs(escalaAtual.x);
            float larguraLocal = sprite.getLocalBounds().width;

            if (dirX > 0.f)
            {
                sprite.setOrigin(0.f, 0.f);
                sprite.setScale(absEscalaX, escalaAtual.y);
            }
            else if (dirX < 0.f)
            {
                sprite.setOrigin(larguraLocal, 0.f);
                sprite.setScale(-absEscalaX, escalaAtual.y);
            }
        }

        void Personagem::setNome(const string& n)
        {
            nome = n;
        }

        void Personagem::salvarDataBuffer() 
        {
            Entidade::salvarDataBuffer();
            buffer << numVidas << ' ';
        }

        void Personagem::setNoChao(bool grounded) 
        {
            noChao = grounded;
            if (noChao)
		        velocidade.y = 0.f;
        }

        const bool Personagem::getNoChao() const 
        {
            return noChao;
        }

        void Personagem::operator-=(int dano) 
        {
            numVidas -= dano;
            if (numVidas < 0)
                numVidas = 0;
        }

		void Personagem::setNumVidas(int vida)
		{
			numVidas = vida;
		}

        const int Personagem::getNumVidas() const 
        {
            return numVidas;
        }

    } 
}