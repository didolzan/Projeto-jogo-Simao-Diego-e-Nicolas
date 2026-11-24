#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Plataforma::altura = 30.0f;
		const float Plataforma::comprimento = 200.0f;

		Plataforma::Plataforma(int id_t, bool atv, bool d, bool sol, float flut) :
			Obstaculo(id_t, atv, d, sol),
			flutuacao(flut),
			distPercorrida(0.f)
		{
			corpo.setSize(sf::Vector2f(comprimento, altura));
			velocidade.y = 0.5f;

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float comprimentoSprite = comprimento / static_cast<float>(pTex->getSize().x);
				float alturaSprite = altura / static_cast<float>(pTex->getSize().y);
				sprite.setScale(comprimentoSprite, alturaSprite);
			}
		}

		Plataforma::~Plataforma()
		{
		}
		void Plataforma::executar()
		{
			aplicarGravidade();
			velocidade.y -= gravidade;

			if (flutuacao > 0.f)
			{
				y += velocidade.y;
				distPercorrida += abs(velocidade.y);

				if (distPercorrida >= flutuacao)
				{
					velocidade.y = -velocidade.y;
					distPercorrida = 0.f;
				}
			}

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
				float velYJog = pJ->getVelocidades().y;

				if (velYJog >= 0.f)
				{
					sf::Vector2f tamJog = pJ->getCorpo().getSize();
					float baseJog = pJ->getY() + tamJog.y;
					float sobreposicaoTopo = baseJog - y;
					float margemPouso = velYJog + abs(velocidade.y) + 4.f;

					if (sobreposicaoTopo >= 0.f && sobreposicaoTopo <= margemPouso)
					{
						pJ->setPosicao(pJ->getX(), y - tamJog.y);
						pJ->setVelocidadeY(0.f);
						pJ->setNoChao(true);
					}
				}
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Plataforma de id: " << getId() << endl;
			}
		}
		const float Plataforma::getFlutuacao()
		{
			return flutuacao;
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