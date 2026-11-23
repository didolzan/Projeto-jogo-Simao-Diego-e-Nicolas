#include "Lobo.h"

namespace Entidades
{
	namespace Personagens
	{
		Jogador* Lobo::pJog = NULL;
		const float Lobo::raioDeteccao = 380.0f;

		Lobo::Lobo(int id_t, float pos_x, float pos_y, int vida, bool atv, int mal, int val, float tam) :
			Inimigo(id_t, pos_x, pos_y, vida, atv, mal, val), 
			tamanho(tam),
			cooldownInvestida(0),
			emInvestida(false)
		{
			velocidadesMaximas = sf::Vector2f(2.5f, 15.f);

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex)
			{
				float escala = tamanho * 0.1f;
				sprite.setScale(escala, escala);
				corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
			}

			setPosicao(pos_x, pos_y);
		}
		Lobo::~Lobo()
		{
		}
		void Lobo::executar()
		{
			aplicarGravidade();
			mover();

			noChao = false;

			x += velocidade.x;
			y += velocidade.y;

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}
		void Lobo::danificar(Jogador* p)
		{
			if (p)
			{
				int dano = nivelMaldade;
				if (emInvestida)
					dano += 1;

				p->operator-=(dano);
			}
			else
				cerr << "Erro: ponteiro para Jogador nulo em Lobo::danificar()" << endl;
		}
		void Lobo::salvar()
		{
			//FAZER
		}

		void Lobo::darInvestida()
		{
			if (!pJog)
			{
				cout << "Erro: ponteiro para Jogador nulo em Lobo" << endl;
				return;
			}

			emInvestida = true;
			noChao = false;
			cooldownInvestida = 120;

			velocidade.y = -8.f;
			if (pJog->getX() >= x)
				velocidade.x = 13.f;
			else
				velocidade.x = -13.f;
		}

		void Lobo::mover()
		{
			if (cooldownInvestida > 0)
				cooldownInvestida--;

			if (emInvestida && noChao)
			{
				emInvestida = false;
				velocidade.x = 0.f;
			}

			if (!emInvestida)
			{
				velocidade.x = 0.f;

				if (pJog && pJog->getNumVidas() > 0)
				{
					sf::Vector2f tamLobo = corpo.getSize();
					sf::Vector2f tamJog = pJog->getCorpo().getSize();

					float centroLoboX = x + tamLobo.x / 2.f;
					float centroLoboY = y + tamLobo.y / 2.f;
					float centroJogX = pJog->getX() + tamJog.x / 2.f;
					float centroJogY = pJog->getY() + tamJog.y / 2.f;

					float distX = centroJogX - centroLoboX;
					float distY = centroJogY - centroLoboY;
					float distancia = sqrt(distX * distX + distY * distY);

					if (distancia <= raioDeteccao)
					{
						if (cooldownInvestida <= 0 && noChao)
							darInvestida();
						else
							perseguir(pJog);
					}
				}
			}

			sf::Vector2f escalaAtual = sprite.getScale();
			float absEscalaX = std::abs(escalaAtual.x);
			float larguraLocal = sprite.getLocalBounds().width;

			if (velocidade.x < 0.f)
			{
				sprite.setOrigin(0.f, 0.f);
				sprite.setScale(absEscalaX, escalaAtual.y);
			}
			else if (velocidade.x > 0.f)
			{
				sprite.setOrigin(larguraLocal, 0.f);
				sprite.setScale(-absEscalaX, escalaAtual.y);
			}
		}

		const float Lobo::getTamanho()
		{
			return tamanho;
		}

		void Lobo::setJogador(Jogador* p)
		{
			pJog = p;
		}
	}
}