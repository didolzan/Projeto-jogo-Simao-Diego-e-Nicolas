#include "Fase.h"
#include <cstddef>

namespace Fases
{
	Fase::Fase() :
		lista_ents(), Ente(), GC(), pJog1(NULL), pJog2(NULL), maxCaveiras(5), maxPlataformas(6)
	{
		plataformas.clear();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador, Jogador* jogador2) :
		lista_ents(), Ente(), GC(), pJog1(jogador), pJog2(jogador2), maxCaveiras(5), maxPlataformas(6)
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

	void Fase::criarCaveiras()
	{

		const int MIN_CAVEIRAS = 3;
		int NUM_CAVEIRAS = rand() % 3 + MIN_CAVEIRAS;
		const float POS_X[5] = {490, 700, 1060 , 860, 580};
		const float DIST_PATRULHA[5] = {60, 200, 120, 90, 150};
	
		for ( int i = 0; i < NUM_CAVEIRAS; i++)
		{
			
			Caveira* pCaveira = new Caveira();
			pCaveira->setPosicao(POS_X[i], 500);
			pCaveira->setDistPatrulha(DIST_PATRULHA[i]);
			GC.incluirInimigo(pCaveira);
			lista_ents.incluir(pCaveira);
		}
	}

	void Fase::criarPlataformas()
	{
		const int MIN_PLATAFORMAS = 3;
		int NUM_PLATAFORMAS = rand() % 4 + MIN_PLATAFORMAS;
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
		const float LARGURA_J = 1280;
		const float ALTURA_J = 720;
		const float PISO = 580;
		if (pGG)
		{
			sf::Texture* pTexFundo = pGG->carregarTextura(10);
			if (pTexFundo)
			{
				fundo.setTexture(*pTexFundo);
				sf::Vector2u tamTex = pTexFundo->getSize();
				if (tamTex.x > 0 && tamTex.y > 0)
				{
					float escalaX = LARGURA_J / static_cast<float>(tamTex.x);
					float escalaY = PISO / static_cast<float>(tamTex.y);
					fundo.setScale(escalaX, escalaY);
				}
				fundo.setPosition(0.f, 0.f);
			}
		}

		chao.setSize(sf::Vector2f(LARGURA_J, ALTURA_J - PISO));
		chao.setPosition(0, PISO);
		chao.setFillColor(sf::Color::White);

		if (pGG)
		{
			sf::Texture* pTex = pGG->carregarTextura(2);
			if (pTex)
				chao.setTexture(pTex);
		}

		GC.setChao(&chao);
	}

	void Fase::configurarFundo(int idTextura)
	{
		const float LARGURA_J = 1280.f;
		const float PISO = 580.f;

		if (pGG)
		{
			sf::Texture* pTexFundo = pGG->carregarTextura(idTextura);
			if (pTexFundo)
			{
				fundo.setTexture(*pTexFundo);
				sf::Vector2u tamTex = pTexFundo->getSize();
				if (tamTex.x > 0 && tamTex.y > 0)
				{
					float escalaX = LARGURA_J / static_cast<float>(tamTex.x);
					float escalaY = PISO / static_cast<float>(tamTex.y);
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
		}
	}
}