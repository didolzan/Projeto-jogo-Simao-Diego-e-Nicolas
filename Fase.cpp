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
		Fase::Fase(Jogador* jogador) :
		lista_ents(), Ente(), GC()
	{
		criarCaveiras();
		criarPlataformas();
		criarCenario();
		lista_ents.incluir(jogador);
		GC.setJogador(jogador);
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
		Caveira* pCaveira = new Caveira();
		pCaveira->setPosicao(700.f, 500.f);
		pCaveira->setDistPatrulha(200.f);
		GC.incluirInimigo(pCaveira);
		lista_ents.incluir(pCaveira);
	}

	void Fase::criarPlataformas()
	{
		Plataforma* pPlat = new Plataforma();
		lista_ents.incluir(pPlat);
		GC.incluirObstaculo(pPlat);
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