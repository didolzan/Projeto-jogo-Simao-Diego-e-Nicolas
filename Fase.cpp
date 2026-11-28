#include "Fase.h"
#include "Constantes_Tamanho.h"
#include <cstddef>

namespace Fases
{
	Fase::Fase() :
		lista_ents(), Ente(), GC(), pJog1(NULL), pJog2(NULL), maxCaveiras(5), maxPlataformas(6), terminou(0)
	{
		plataformas.clear();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador, Jogador* jogador2) :
		lista_ents(), Ente(), GC(), pJog1(jogador), pJog2(jogador2), maxCaveiras(5), maxPlataformas(6), terminou(0)
	{
		plataformas.clear();
		criarCenario();
		lista_ents.incluir(jogador);
		GC.incluirJogador(jogador);
		if (jogador2)
		{
			lista_ents.incluir(jogador2);
			GC.incluirJogador(jogador2);
		}
	}

	Fase::~Fase()
	{
		plataformas.clear();
		pJog1 = NULL;
		pJog2 = NULL;
	}

	void Fase::executar()
	{
		desenharCenario();
		lista_ents.percorrerExecutar();
		GC.executar();
		lista_ents.percorrerDesenhar();
		verificarFim();
	}

	void Fase::incluirProjetil(Magia* pMag)
	{
		if (pMag)
		{
			lista_ents.incluir(pMag);
			GC.incluirProjetil(pMag);
		}
	}

	const int Fase::getMaxCaveiras() const
	{
		return maxCaveiras;
	}

	const int Fase::getMaxPlataformas() const
	{
		return maxPlataformas;
	}

	const bool Fase::getTerminou() const
	{
		return terminou;
	}

	void Fase::verificarFim()
	{
		const float FRACAO_MEIO = 0.2f; //fator de tolerancia
		Jogador* jogs[2] = { pJog1, pJog2 };

		float centroPortaX = porta.getPosition().x + porta.getSize().x / 2.f;
		float margemX = porta.getSize().x * FRACAO_MEIO;
		float topoPorta = porta.getPosition().y;
		float basePorta = porta.getPosition().y + porta.getSize().y;

		for (int i = 0; i < 2; i++)
		{
			if (jogs[i] && jogs[i]->getNumVidas() > 0)
			{
				sf::Vector2f tamJog = jogs[i]->getCorpo().getSize();
				float centroJogX = jogs[i]->getX() + tamJog.x / 2;
				float centroJogY = jogs[i]->getY() + tamJog.y / 2;

				if (centroJogX >= centroPortaX - margemX && centroJogX <= centroPortaX + margemX && centroJogY >= topoPorta && centroJogY <= basePorta) // se estiver no meio da porta * fator de tolerancia, fase acaba
					terminou = true;
			}
		}
	}

	void Fase::criarCaveiras()
	{

		const int MIN_CAVEIRAS = 3;
		int NUM_CAVEIRAS = MIN_CAVEIRAS + rand() % (maxCaveiras - MIN_CAVEIRAS + 1);
		const float POS_X[5] = {490, 700, 1060 , 860, 580};
		const float DIST_PATRULHA[5] = {60, 200, 120, 90, 150};
	
		for ( int i = 0; i < NUM_CAVEIRAS; i++)
		{
			
			Caveira* pCaveira = new Caveira();
			pCaveira->setPosicao(POS_X[i], Constantes::PISO - 80);
			pCaveira->setDistPatrulha(DIST_PATRULHA[i]);
			GC.incluirInimigo(pCaveira);
			lista_ents.incluir(pCaveira);
		}
	}

	void Fase::criarPlataformas()
	{
		const int MIN_PLATAFORMAS = 3;
		int NUM_PLATAFORMAS = MIN_PLATAFORMAS + rand() % (maxPlataformas - MIN_PLATAFORMAS + 1);
		const float POS_X[6] = {400, 700, 1000, 550, 850, 700};
		const float POS_Y[6] = {450, 450, 450, 350, 350, 250};
		for (int i = 0; i < NUM_PLATAFORMAS; i++)
		{
			Plataforma* pPlat = new Plataforma();
			pPlat->setPosicao(POS_X[i], POS_Y[i]);
			lista_ents.incluir(pPlat);
			GC.incluirObstaculo(pPlat);
			plataformas.push_back(pPlat);
		}
	}

	void Fase::criarCenario()
	{
	
		configurarFundo(10);
		

		chao.setSize(sf::Vector2f(Constantes::LARGURA_J,Constantes::ALTURA_J - Constantes::PISO));
		chao.setPosition(0, Constantes::PISO);
		chao.setFillColor(sf::Color::White);

		if (pGG)
		{
			sf::Texture* pTex = pGG->carregarTextura(2);
			if (pTex)
			{
				pTex->setRepeated(true);
				chao.setTexture(pTex);

			}
		}

		const float LARGURA_PORTA = 80;
		const float ALTURA_PORTA = 80;
		const float MARGEM_PORTA = 20;

		porta.setSize(sf::Vector2f(LARGURA_PORTA, ALTURA_PORTA));
		porta.setPosition(Constantes::LARGURA_J - MARGEM_PORTA - LARGURA_PORTA,Constantes::PISO - ALTURA_PORTA);
		porta.setFillColor(sf::Color::White);

		if (pGG)
		{
			sf::Texture* pTex = pGG->carregarTextura(12);
			if (pTex)
				porta.setTexture(pTex);
		}

		GC.setChao(&chao);
	}

	void Fase::configurarFundo(int idTextura)
	{
		if (pGG)
		{
			sf::Texture* pTexFundo = pGG->carregarTextura(idTextura);
			if (pTexFundo)
			{
				fundo.setTexture(*pTexFundo);
				sf::Vector2u tamTex = pTexFundo->getSize();
				if (tamTex.x > 0 && tamTex.y > 0)
				{
					float escalaX = Constantes::LARGURA_J / static_cast<float>(tamTex.x);
					float escalaY = Constantes::PISO / static_cast<float>(tamTex.y);
					fundo.setScale(escalaX, escalaY);
				}
				fundo.setPosition(0.f, 0.f);
			}
		}
	}

	void Fase::desenharCenario()
	{
		if (pGG)
		{
			pGG->desenharElemento(fundo);
			pGG->desenharElemento(chao);
			pGG->desenharElemento(porta);
		}
	}
}