#include "Teia.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Teia::lado = 40.0f;
		const float Teia::fatorHorizontal = 0.5f;
		const float Teia::fatorVertical = 0.7f;

		Teia::Teia(int identificacao, bool atv, bool d, bool sol) :
			Obstaculo(identificacao, atv, d, sol)
		{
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
		}

		void Teia::executar()
		{
			aplicarGravidade();
			velocidade.y -= gravidade;
			y += velocidade.y;
			x += velocidade.x;

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);

			if (jogadorNaTeia)
			{
				if (rand() % 100 == 0)
				{
					ativo = false;
				}
				jogadorNaTeia = false;
			}
		}

		void Teia::salvar()
		{
			//FAZER
		}

		void Teia::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				jogadorNaTeia = true;
				sf::Vector2f vel = pJ->getVelocidades();

				float recuoX = vel.x * (1.0f - fatorHorizontal);
				float novoX = pJ->getX() - recuoX;
				float novoY = pJ->getY();

				if (vel.y < 0.f)
				{
					float recuoY = vel.y * (1.0f - fatorVertical);
					novoY -= recuoY;
					pJ->setVelocidadeY(vel.y * fatorVertical);
				}

				else if (vel.y > 0.f)
				{
					float recuoY = vel.y * (1.0f - fatorVertical);
					novoY -= recuoY;
					pJ->setVelocidadeY(vel.y * fatorVertical);
				}

				pJ->setPosicao(novoX, novoY);
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Teia de id: " << getId() << endl;
			}
		}

		const float Teia::getLado()
		{
			return lado;
		}
	}
}