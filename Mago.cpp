#include "Mago.h"
#include "Fase.h"

namespace Entidades
{
	namespace Personagens
	{
		const float Mago::raioDeteccao = 800.0f;
		Mago::Mago(bool atv, int vida, int mal, int val, float dist) :
			Inimigo(atv, vida, (mal > 0 ? mal : (rand() % 3) + 5), val),
			forca(nivelMaldade > 4 ? nivelMaldade - 3 : 1),
			cooldownMagia(150),
			distanciaIdeal( dist > 0.f ? dist :((rand() % 200) + 200) / 1.f),
			pJog1(NULL),
			pJog2(NULL),
			pFase(NULL)
		{
			if (vida <= 0)
				setVida(nivelMaldade > 4 ? nivelMaldade - 3 : 1);

			carregarTextura(8);
			velocidadesMaximas = sf::Vector2f(0.7f * fatorVelocidade(5), 15.f);

			const sf::Texture* pTex = sprite.getTexture();
			if (pTex)
			{
				float escala = 0.045f;
				sprite.setScale(escala, escala);
				corpo.setSize(sf::Vector2f(pTex->getSize().x * escala, pTex->getSize().y * escala));
			}
		}

		Mago::~Mago()
		{
			pJog1 = NULL;
			pJog2 = NULL;
			pFase = NULL;
		}

		void Mago::executar()
		{
			aplicarGravidade();
			mover();
			olharParaAlvo();
			lancarMagia();

			noChao = false;

			x += velocidade.x;
			y += velocidade.y;

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}

		void Mago::danificar(Jogador* p)
		{
			const int DANO_CONTATO = 1;
			if (p)
			{
				if (!p->emInvulnerabilidade())
					p->operator-=(DANO_CONTATO);
			}
			else
				cerr << "Erro: ponteiro para Jogador nulo em Mago::danificar()" << endl;
		}
		void Mago::salvarDataBuffer()
		{
			Inimigo::salvarDataBuffer();
			buffer << forca << ' ' << cooldownMagia << ' ' << distanciaIdeal << ' ';
		}
		void Mago::salvar()
		{
			salvarDataBuffer();
			ofstream arquivo("Saves/Mago.txt", ios::app);
			arquivo << buffer.str() << std::endl;
		}

		void Mago::mover()
		{
			velocidade.x = 0.f;

			Jogador* pAlvo = getJogadorMaisProximo();
			if (pAlvo && calcularDistancia(pAlvo) <= raioDeteccao)
			{
				float dist = calcularDistancia(pAlvo);

				if (dist > distanciaIdeal + 2.f)
				{
					if (pAlvo->getX() >= x)
						velocidade.x = velocidadesMaximas.x;
					else
						velocidade.x = -velocidadesMaximas.x;
				}
				else if (dist < distanciaIdeal - 2.f)
				{
					if (pAlvo->getX() >= x)
						velocidade.x = -velocidadesMaximas.x;
					else
						velocidade.x = velocidadesMaximas.x;
				}
			}
		}

		Magia* Mago::lancarMagia()
		{
			if (cooldownMagia > 0)
				cooldownMagia--;

			if (cooldownMagia <= 0)
			{
				Jogador* pAlvo = getJogadorMaisProximo();
				if (pAlvo && calcularDistancia(pAlvo) <= raioDeteccao)
				{
					cooldownMagia = 150;

					sf::Vector2f tamMago = corpo.getSize();
					sf::Vector2f tamJog = pAlvo->getCorpo().getSize();

					float origemX = x + tamMago.x / 2.f;
					float origemY = y;

					float distX = (pAlvo->getX() + tamJog.x / 2.f) - origemX;
					float distY = (pAlvo->getY() + tamJog.y / 2.f) - origemY;
					float dist = sqrt(distX * distX + distY * distY);

					Magia* pMag = new Magia();
					float velTotal = pMag->getVelocidadeBase() * (float) forca;

					pMag->setPosicao(origemX, origemY);
					if (dist > 0.f)
					{
						pMag->setVelocidadeX((distX / dist) * velTotal);
						pMag->setVelocidadeY((distY / dist) * velTotal);
					}
					pMag->setDano(forca);

					if (pFase)
						pFase->incluirProjetil(pMag);

					return pMag;
				}
			}

			return NULL;
		}

		float Mago::calcularDistancia(Jogador* pJ)
		{
			sf::Vector2f tamMago = corpo.getSize();
			sf::Vector2f tamJog = pJ->getCorpo().getSize();

			float centroMagoX = x + tamMago.x / 2.f;
			float centroMagoY = y + tamMago.y / 2.f;
			float centroJogX = pJ->getX() + tamJog.x / 2.f;
			float centroJogY = pJ->getY() + tamJog.y / 2.f;

			float distX = centroJogX - centroMagoX;
			float distY = centroJogY - centroMagoY;

			return sqrt(distX * distX + distY * distY);
		}

		Jogador* Mago::getJogadorMaisProximo()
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

		void Mago::olharParaAlvo()
		{
			Jogador* pAlvo = getJogadorMaisProximo();
			if (!pAlvo)
				return;   // sem jogador vivo, mantém a direção atual

			float centroMagoX = x + corpo.getSize().x / 2.f;
			float centroAlvoX = pAlvo->getX() + pAlvo->getCorpo().getSize().x / 2.f;

			virarSprite(centroAlvoX - centroMagoX);
		}

		void Mago::setForca(short int f)
		{
			forca = f;
		}
		const short int Mago::getForca() const
		{
			return forca;
		}

		void Mago::setJogador1(Jogador* p)
		{
			pJog1 = p;
		}

		void Mago::setJogador2(Jogador* p)
		{
			pJog2 = p;
		}

		void Mago::setFase(Fase* pF)
		{
			pFase = pF;
		}
	}
}