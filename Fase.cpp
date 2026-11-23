#include "Fase.h"
#include <cstddef>

namespace Fases
{
	Fase::Fase() :
		lista_ents(), Ente(), GC()
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador, Jogador* jogador2) :
		lista_ents(), Ente(), GC()
	{
		criarCaveiras();
		criarPlataformas();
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
	}

	void Fase::executar()
	{
		desenharCenario();
		lista_ents.percorrerExecutar();
		GC.executar();
		lista_ents.percorrerDesenhar();
	}

	void Fase::criarCaveiras()
	{

		const int NUM_CAVEIRAS = 3;
		const float POS_X[NUM_CAVEIRAS] = {490, 700, 1060};
		const float DIST_PATRULHA[NUM_CAVEIRAS] = {60, 200, 120};
	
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
		const int NUM_PLATAFORMAS = 3;
		const float POS_X[NUM_PLATAFORMAS] = {400, 700, 1000};
		const float POS_Y[NUM_PLATAFORMAS] = {450, 450, 450};
		for (int i = 0; i < NUM_PLATAFORMAS; i++)
		{
			Plataforma* pPlat = new Plataforma();
			pPlat->setPosicao(POS_X[i], POS_Y[i]);
			lista_ents.incluir(pPlat);
			GC.incluirObstaculo(pPlat);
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