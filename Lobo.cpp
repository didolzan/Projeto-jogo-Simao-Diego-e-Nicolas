#include "Lobo.h"

namespace Entidades
{
	namespace Personagens
	{
		const float Lobo::raioDeteccao = 400.0f;

		Lobo::Lobo( bool atv, int vida,  int mal, int val, float tam) :
			Inimigo(atv, vida, mal, val),
			tamanho( tam > 0.f ? tam : ((rand() % 15) + 15) / 10.f),
			cooldownInvestida(0),
			emInvestida(false),
			pJog1(NULL),
			pJog2(NULL)
		{
			carregarTextura(7);
			velocidadesMaximas = sf::Vector2f(2.f, 15.f);

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex)
			{
				float escala = tamanho * 0.1f;
				sprite.setScale(escala, escala);
				corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
			}
		}
		Lobo::~Lobo()
		{
			pJog1 = NULL;
			pJog2 = NULL;
		}
		void Lobo::executar()
		{
			aplicarGravidade();
			darInvestida();
			if (!emInvestida)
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
				if (!p->emInvulnerabilidade())
				{
					int dano = nivelMaldade;
					if (emInvestida)
						dano += 1;

					p->operator-=(dano);
				}
			}
			else
				cerr << "Erro: ponteiro para Jogador nulo em Lobo::danificar()" << endl;
		}
		void Lobo::salvarDataBuffer()
		{
			Inimigo::salvarDataBuffer();
			buffer << tamanho << ' ' << cooldownInvestida << ' ' << emInvestida << ' ';
		}
		void Lobo::salvar()
		{
			salvarDataBuffer();
			ofstream arquivo("Saves/Lobo.txt", ios::app);
			arquivo << buffer.str() << std::endl;
		}

		void Lobo::darInvestida()
		{
			if (cooldownInvestida > 0)
				cooldownInvestida--;

			if (emInvestida && noChao)
			{
				emInvestida = false;
				velocidade.x = 0.f;
			}

			if (!emInvestida && cooldownInvestida <= 0 && noChao)
			{
				Jogador* pAlvo = getJogadorMaisProximo();
				if (pAlvo && calcularDistancia(pAlvo) <= raioDeteccao)
				{
					emInvestida = true;
					noChao = false;
					cooldownInvestida = 180;

					velocidade.y = -8.f;
					if (pAlvo->getX() >= x)
						velocidade.x = 12.f;
					else
						velocidade.x = -12.f;
				}
			}
		}

		void Lobo::mover()
		{
			velocidade.x = 0.f;

			Jogador* pAlvo = getJogadorMaisProximo();
			if (pAlvo && calcularDistancia(pAlvo) <= raioDeteccao)
				perseguir(pAlvo);

			sf::Vector2f escalaAtual = sprite.getScale();
			float absEscalaX = abs(escalaAtual.x);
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

		float Lobo::calcularDistancia(Jogador* pJ)
		{
			sf::Vector2f tamLobo = corpo.getSize();
			sf::Vector2f tamJog = pJ->getCorpo().getSize();

			float centroLoboX = x + tamLobo.x / 2.f;
			float centroLoboY = y + tamLobo.y / 2.f;
			float centroJogX = pJ->getX() + tamJog.x / 2.f;
			float centroJogY = pJ->getY() + tamJog.y / 2.f;

			float distX = centroJogX - centroLoboX;
			float distY = centroJogY - centroLoboY;

			return sqrt(distX * distX + distY * distY);
		}

		Jogador* Lobo::getJogadorMaisProximo()
		{
			Jogador* pAlvo = NULL;
			float menorDist = 0.f;

			if (pJog1 && pJog1->getNumVidas() > 0)
			{
				menorDist = calcularDistancia(pJog1);
				pAlvo = pJog1;
			}

			if (pJog2 && pJog2->getNumVidas() > 0)
			{
				float dist2 = calcularDistancia(pJog2);
				if (!pAlvo || dist2 < menorDist)
				{
					menorDist = dist2;
					pAlvo = pJog2;
				}
			}

			return pAlvo;
		}

		const float Lobo::getTamanho()
		{
			return tamanho;
		}

		void Lobo::setJogador1(Jogador* p)
		{
			pJog1 = p;
		}

		void Lobo::setJogador2(Jogador* p)
		{
			pJog2 = p;
		}
	}
}