#include "Bloco.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Bloco::Bloco(int identificacao, int pos_x, int pos_y, bool d, bool atv, float l) :
			Obstaculo(identificacao, pos_x, pos_y, d, atv),
			lado(l)
		{
			velocidadesMaximas = sf::Vector2f(3.f, 15.f);
			corpo.setSize(sf::Vector2f(lado, lado));

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float escalaX = lado / static_cast<float>(pTex->getSize().x);
				float escalaY = lado / static_cast<float>(pTex->getSize().y);
				sprite.setScale(escalaX, escalaY);
			}

			setPosicao(pos_x, pos_y);
		}

		Bloco::~Bloco()
		{
		}

		void Bloco::executar()
		{
			mover();
			aplicarGravidade();

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}

		void Bloco::mover()
		{
			x += velocidade.x;
			y += velocidade.y;

			velocidade.x = 0.f;
		}

		void Bloco::salvar()
		{
			//FAZER
		}

		void Bloco::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				sf::Vector2f tamJog = pJ->getCorpo().getSize();
				float baseJog = pJ->getY() + tamJog.y;
				float direitaJog = pJ->getX() + tamJog.x;

				if (baseJog >= y - 1.f && baseJog <= y + 1.f)
					pJ->setNoChao(true);
				else if ((baseJog > y + 2.f) && (pJ->getY() < y + lado - 2.f))
				{
					float velJogX = pJ->getVelocidades().x;

					if (direitaJog <= x + 1.f && velJogX > 0.f)
						velocidade.x = velJogX * 0.6f;
					
					else if (pJ->getX() >= x + lado - 1.f && velJogX < 0.f)
						velocidade.x = velJogX * 0.6f;
				}
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Bloco de id: " << getId() << endl;
			}
		}

		void Bloco::setLado(float l)
		{
			lado = l;
		}

		const float Bloco::getLado() const
		{
			return lado;
		}
	}
}