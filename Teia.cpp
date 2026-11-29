#include "Teia.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Teia::lado = 60.0f;

		Teia::Teia(bool atv, bool sol, float fh, float fv) :
			Obstaculo(atv, sol),
			fatorHorizontal( fh > 0.f ? fh : ((rand() % 40) + 40) / 100.f), //aceita valores salvos 
			fatorVertical( fv > 0.f ? fv : ((rand() % 40) + 40) / 100.f), // aceita valores salvos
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
			resistirGravidade();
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
			buffer << fatorHorizontal << ' ' << fatorVertical << ' ';
		}
		void Teia::salvar()
		{
			salvarDataBuffer();  
			ofstream arquivo("Saves/Teia.txt", ios::app); 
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
				pJ->setVelocidadeX(vel.x * fatorH);

				if (vel.y != 0.f)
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