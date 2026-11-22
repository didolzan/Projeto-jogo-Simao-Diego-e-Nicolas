#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Plataforma::altura = 30.0f;
		const float Plataforma::comprimento = 200.0f;

		Plataforma::Plataforma(int id_t, float pos_x, float pos_y, bool d, bool sol, bool atv) :
			Obstaculo(id_t, pos_x, pos_y, d, sol, atv)
		{
			corpo.setSize(sf::Vector2f(comprimento, altura));

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float comprimentoSprite = comprimento / static_cast<float>(pTex->getSize().x);
				float alturaSprite = altura / static_cast<float>(pTex->getSize().y);
				sprite.setScale(comprimentoSprite, alturaSprite);
			}

			setPosicao(pos_x, pos_y);
		}

		Plataforma::~Plataforma()
		{
		}
		void Plataforma::executar()
		{
			aplicarGravidade();
			velocidade.y -= gravidade;
			y += velocidade.y;
			x += velocidade.x;

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}
		void Plataforma::salvar()
		{
			//FAZER
		}
		void Plataforma::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				sf::Vector2f tamJog = pJ->getCorpo().getSize();
				float baseJog = pJ->getY() + tamJog.y;

				if (baseJog >= y - 1.f && baseJog <= y + 1.f)
					pJ->setNoChao(true);
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Plataforma de id: " << getId() << endl;
			}
		}
		const float Plataforma::getComprimento()
		{
			return comprimento;
		}
		const float Plataforma::getAltura()
		{
			return altura;
		}
	}
}