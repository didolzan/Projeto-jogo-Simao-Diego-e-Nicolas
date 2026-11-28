#include "Magia.h"

namespace Entidades
{
	Magia::Magia(bool atv) :
		Entidade(atv),
		dano(1),
		velocidadeBase(3.5f)
	{
		carregarTextura(9);
		const sf::Texture* pTex = sprite.getTexture();
		if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
		{
			float escala = 0.3f;
			sprite.setScale(escala, escala);
			corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
		}
		else
		{
			corpo.setSize(sf::Vector2f(20.f, 20.f));
		}
	}

	Magia::~Magia()
	{
	}

	void Magia::executar()
	{
		aplicarGravidade();
		velocidade.y -= gravidade;

		x += velocidade.x;
		y += velocidade.y;

		sprite.setPosition(x, y);
		corpo.setPosition(x, y);
	}

	void Magia::salvarDataBuffer()
	{
		Entidade::salvarDataBuffer();
		buffer << dano << ' ';
	}
	void Magia::salvar()
	{
		salvarDataBuffer();
		ofstream arquivo("Magia.txt", ios::app);
		arquivo << buffer.str() << std::endl;
	}

	void Magia::danificar(Jogador* pJ)
	{
		if (pJ)
		{
			if (!pJ->emKnockback())
			{
				sf::Vector2f tamJog = pJ->getCorpo().getSize();
				sf::Vector2f tamMag = corpo.getSize();

				float dist_x = (pJ->getX() + tamJog.x / 2.f) - (x + tamMag.x / 2.f);
				if (dist_x < 0.f)
					pJ->aplicarKnockback(-9.f, -7.f);
				else 
					pJ->aplicarKnockback(9.f, -7.f);
				pJ->operator-=(dano);

				if (pJ->getNumVidas() <= 0)
					cout << "Jogador morreu!" << endl;
			}
		}
		else
		{
			cout << "pJ nulo em danificar de Magia de id: " << getId() << endl;
		}
	}

	void Magia::setDano(int d)
	{
		dano = (d > 0) ? d : 1;
	}

	const int Magia::getDano() const
	{
		return dano;
	}

	const float Magia::getVelocidadeBase()
	{
		return velocidadeBase;
	}
}