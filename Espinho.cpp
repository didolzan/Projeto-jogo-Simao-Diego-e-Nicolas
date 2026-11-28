#include "Espinho.h"

namespace Entidades
{
	namespace Obstaculos
	{
		Espinho::Espinho(bool atv, bool sol, short int dde) :
			Obstaculo(atv, sol), 
			danosidade(dde),
			pPlataforma(NULL)
		{
			carregarTextura(5);
			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float escala = 0.9f;
				sprite.setScale(escala, escala);
				corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
			}
			else
			{
				corpo.setSize(sf::Vector2f(40.f, 40.f));
			}
		}

		Espinho::~Espinho()
		{
			pPlataforma = NULL;
		}

		void Espinho::executar()
		{
			if (pPlataforma)
				y = pPlataforma->getY() - corpo.getSize().y;
			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}
		void Espinho::salvarDataBuffer()
		{
			Obstaculo::salvarDataBuffer(); 
			buffer << danosidade << ' ';
		}

		void Espinho::salvar()
		{
			salvarDataBuffer();
			ofstream arquivo("Espinho.txt", ios::app);
			arquivo << buffer.str() << endl;
		}

		void Espinho::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				if (!pJ->emKnockback())
				{
					sf::Vector2f tamJog = pJ->getCorpo().getSize();
					sf::Vector2f tamEsp = corpo.getSize();

					float dist_x = (pJ->getX() + tamJog.x / 2.f) - (x + tamEsp.x / 2.f);
					float dirX = (dist_x < 0.f) ? -1.f : 1.f;
					float multKnockback = danoso ? 1.5f : 1.f;

					pJ->aplicarKnockback(dirX * 9.f * multKnockback, -7.f * multKnockback);

					if (danoso)
						pJ->operator-=(danosidade);

					if (pJ->getNumVidas() <= 0)
						cout << "Jogador morreu!" << endl;
				}
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Espinho de id: " << getId() << endl;
			}
		}

		void Espinho::setPlataforma(Plataforma* pPlat)
		{
			pPlataforma = pPlat;
		}

		const short int Espinho::getDanosidade() const
		{
			return danosidade;
		}
	}
}