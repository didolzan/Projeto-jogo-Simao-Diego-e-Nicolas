#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Plataforma::altura = 30.0f;
		const float Plataforma::comprimento = 280.0f;

		Plataforma::Plataforma(bool atv, bool sol, float flut, float dist) :
			Obstaculo(atv, sol),
			flutuacao( flut > 0.f ? flut : ((rand() % 20) + 25) / 1.f),
			distPercorrida(dist)
		{
			carregarTextura(3);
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
			resistirGravidade();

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
		void Plataforma::salvarDataBuffer()
		{
			Obstaculo::salvarDataBuffer(); 
			buffer << flutuacao << ' ' << distPercorrida << ' ';
		}
		void Plataforma::salvar()
		{
			salvarDataBuffer();  
			ofstream arquivo("Saves/Plataforma.txt", ios::app); 
			arquivo << buffer.str() << endl;
		}
		void Plataforma::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				float velYJog = pJ->getVelocidades().y;
				sf::Vector2f tamJog = pJ->getCorpo().getSize();
				float baseJog = pJ->getY() + tamJog.y;

				if (velYJog >= 0.f && baseJog <= y + 1.f)
				{
					pJ->setVelocidadeY(0.f);
					pJ->setNoChao(true);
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