#include "Teia.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Teia::lado = 40.0f;

		Teia::Teia(bool atv, bool sol) :
			Obstaculo(atv, sol),
			fatorHorizontal(((rand() % 40) + 40) / 100.f),
			fatorVertical(((rand() % 40) + 40) / 100.f),
			jogadorNaTeia(NULL),
			pPlataforma(NULL)
		{
			carregarTextura(4);
			corpo.setSize(sf::Vector2f(lado, lado));

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float escalaX = lado / static_cast<float>(pTex->getSize().x);
				float escalaY = lado / static_cast<float>(pTex->getSize().y);
				sprite.setScale(escalaX, escalaY);
			}
		}

		Teia::~Teia()
		{
			pPlataforma = NULL;
		}

		void Teia::executar()
		{
			aplicarGravidade();
			velocidade.y -= gravidade;
			y += velocidade.y;
			x += velocidade.x;

			if (pPlataforma)
				y = pPlataforma->getY() - getLado();

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);

			if (jogadorNaTeia)
			{
				if (rand() % 500 == 0)
					ativo = false;
				jogadorNaTeia = false;
			}
		}
		void Teia::salvarDataBuffer()
		{
			Obstaculo::salvarDataBuffer();
		}
		void Teia::salvar()
		{
			salvarDataBuffer();  
			ofstream arquivo("Teia.txt", ios::app); 
			arquivo << buffer.str() << endl;
		}

		void Teia::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				jogadorNaTeia = true;
				sf::Vector2f vel = pJ->getVelocidades();

				float fatorH = fatorHorizontal;
				float fatorV = fatorVertical;

				if (danoso)
				{
					fatorH /= 2.f;
					fatorV /= 2.f;
				}

				float recuoX = vel.x * (1.0f - fatorH);
				float novoX = pJ->getX() - recuoX;
				float novoY = pJ->getY();

				if (vel.y < 0.f)
				{
					float recuoY = vel.y * (1.0f - fatorV);
					novoY -= recuoY;
					pJ->setVelocidadeY(vel.y * fatorV);
				}

				else if (vel.y > 0.f)
				{
					float recuoY = vel.y * (1.0f - fatorV);
					novoY -= recuoY;
					pJ->setVelocidadeY(vel.y * fatorV);
				}

				pJ->setPosicao(novoX, novoY);
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Teia de id: " << getId() << endl;
			}
		}

		void Teia::setPlataforma(Plataforma* pPlat)
		{
			pPlataforma = pPlat;
		}

		const float Teia::getLado()
		{
			return lado;
		}
	}
}