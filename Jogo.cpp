#include "Jogo.h"
#include <stdlib.h>
#include <time.h>


Jogo::Jogo() : 
	GG(),
	pJog1(NULL),
	pJog2(NULL),
	fase_atual(NULL),
	estado_jogo(0),
	numJogadores(1),
	pMenu(NULL)
{
	srand((unsigned int)time(NULL));
	Ente::setGG(&GG);
	pJog1 = new Jogador();
	pMenu = new Menu(0, this);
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
		else if (fase_atual)
			fase_atual->executar();
		
		GG.mostrarFrame();
	}
	if (numJogadores == 2)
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
	pJog1->setPosicao(200, 500);
	
	if (numJogadores == 2)
	{
		if (!pJog2)
		{
			pJog2 = new Jogador();
			pJog2->setTeclas(sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Up, sf::Keyboard::RControl);
		}
		pJog2->setPosicao(80, 500);

	}

	else if (pJog2)
	{
		delete pJog2;
		pJog2 = NULL;
	}

	if (id_fase == 1)

		fase_atual = new Cidade_Abandonada(pJog1, pJog2); // mexer aq  ***********************************************

	else if (id_fase == 2)
	 
		fase_atual = new Masmorra(pJog1, pJog2); 
	
	else 
		cout << "Erro: id de fase" << id_fase << "nao existe em Jogo::criarFase" << endl;

}

void Jogo::mudarEstado(int novo_estado)
{
	if (novo_estado == 0)
	{
		delete fase_atual;
		fase_atual = NULL;
	}
	else if (novo_estado == 1)
		criarFase(1);
	else if (novo_estado == 2)
		criarFase(2);
	else if (novo_estado == 3)
		GG.getJanela()->close();
	estado_jogo = novo_estado;
		
	if ((estado_jogo == 1 || estado_jogo == 2) && fase_atual == NULL)
		estado_jogo = 0;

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

