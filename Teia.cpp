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
			mover();
			aplicarGravidade();
			velocidade.y -= gravidade;

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}

		void Teia::mover()
		{
			x += velocidade.x;
			y += velocidade.y;

			velocidade.x = 0.f;
		}

		void Teia::salvar()
		{
			//FAZER
		}

		void Teia::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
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