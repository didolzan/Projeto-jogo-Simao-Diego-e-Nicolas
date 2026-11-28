#include "Jogo.h"
#include "Constantes_Tamanho.h"
#include <stdlib.h>
#include <time.h>



Jogo::Jogo() :
	GG(),
	pJog1(NULL),
	pJog2(NULL),
	fase_atual(NULL),
	estado_jogo(0),
	numJogadores(1),
	pMenu(NULL),
	pMenuFim(NULL),
	fase_concluida(0)
{
	srand((unsigned int)time(NULL));
	Ente::setGG(&GG);
	pJog1 = new Jogador();
	pMenu = new Menu(0, this, 0);
	pMenuFim = new Menu(0, this, 4);
}

Jogo::~Jogo()
{
	if (fase_atual)
	{
		delete fase_atual;
		fase_atual = NULL;
	}

	if (pMenu)
	{
		delete pMenu;
		pMenu = NULL;
	}
	if (pMenuFim)
	{
		delete pMenuFim;
		pMenuFim = NULL;
	}
	if (pJog1)
	{
		delete pJog1;
		pJog1 = NULL;
	}
	if (pJog2)
	{
		delete pJog2;
		pJog2 = NULL;
	}
}


void Jogo::zerarPontos()
{
	if (pJog1)
		pJog1->zerarPontos();
	if (pJog2)
		pJog2->zerarPontos();

}

void Jogo::restaurarVidas()
{
	if (pJog1)
		pJog1->restaurarVidas();
	if (pJog2)
		pJog2->restaurarVidas();

}
bool Jogo::jogadoresMortos()
{
	if (pJog1->getNumVidas() > 0)
		return false;
	if (pJog2 && pJog2->getNumVidas() > 0)
		return false;
	return true;

}

void Jogo::executar()
{
	while (GG.janelaAberta() && estado_jogo != 3)
	{
		sf::Event evento;

		while (GG.getJanela()->pollEvent(evento))
		{
			if (evento.type == sf::Event::Closed)
				GG.getJanela()->close();
			else if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Escape)
			{
				if (estado_jogo)
					mudarEstado(0);

			}

		}
		GG.limparJanela();
		if (estado_jogo == 0)
			pMenu->executar();
		else if (estado_jogo == 4 || estado_jogo == 5)
			pMenuFim->executar();
		else if (fase_atual)
		{
			fase_atual->executar();
			if (fase_atual->getTerminou())
				mudarEstado(4);
			else if (jogadoresMortos())
				mudarEstado(5);
		}
			
		
		GG.mostrarFrame();
	}
	if (numJogadores == 2 && pJog2) 
	{
		cout << "O jogador 1 obteve " << pJog1->getPontos() << " pontos." << endl;
		cout << "O jogador 2 obteve " << pJog2->getPontos() << " pontos." << endl;
	}
	else
		cout << "O jogador obteve " << pJog1->getPontos() << " pontos." << endl;
}

void Jogo::criarFase(int id_fase)
{
	if (fase_atual)
	{
		delete fase_atual;
		fase_atual = NULL;
	}
	pJog1->setPosicao(200, Constantes::PISO - 80);
	
	if (numJogadores == 2)
	{
		if (!pJog2)
		{
			pJog2 = new Jogador();
			pJog2->setTeclas(sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Up, sf::Keyboard::RControl);
		}
		pJog2->setPosicao(80, Constantes::PISO - 80);

	}

	else if (pJog2)
	{
		delete pJog2;
		pJog2 = NULL;
	}

	if (id_fase == 1)

		fase_atual = new Cidade_Abandonada(pJog1, pJog2); 

	else if (id_fase == 2)
	 
		fase_atual = new Masmorra(pJog1, pJog2); 
	
	else 
		cout << "Erro: id de fase" << id_fase << "nao existe em Jogo::criarFase" << endl;

}

void Jogo::mudarEstado(int novo_estado)
{
	if ((novo_estado == 4 || novo_estado == 5) && estado_jogo != 1 && estado_jogo != 2) // só da pra acabar a fase ou perder quando está em uma
		return;

	if (novo_estado == 0)
	{
		delete fase_atual;
		fase_atual = NULL;
		zerarPontos();
		restaurarVidas();
	}
	else if (novo_estado == 1)
		criarFase(1);
	else if (novo_estado == 2)
		criarFase(2);
	else if (novo_estado == 3)
		GG.getJanela()->close();
	else if (novo_estado == 4)
	{
		fase_concluida = estado_jogo;
		delete fase_atual;
		fase_atual = NULL;
		restaurarVidas(); 
	
		if (numJogadores == 2 && pJog2)
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), pJog2->getPontos());
		else
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), -1);
	}
	else if (novo_estado == 5)
	{
		fase_concluida = 0;
		delete fase_atual;
		fase_atual = NULL;
		restaurarVidas();

		if (numJogadores == 2 && pJog2)
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), pJog2->getPontos());
		else
			pMenuFim->configurarFimDaFase(fase_concluida, 0, pJog1->getPontos(), -1);
	}

	estado_jogo = novo_estado;
		
	if ((estado_jogo == 1 || estado_jogo == 2) && fase_atual == NULL)
		estado_jogo = 0;

}

void Jogo::proxFase()
{
	mudarEstado(fase_concluida + 1);
}

void Jogo::setNumJogadores(int num)
{
	if (num == 1 || num == 2)
		numJogadores = num;
}

const int Jogo::getNumJogadores() const
{
	return numJogadores;
}

