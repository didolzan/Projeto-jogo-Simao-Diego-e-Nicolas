/*

#include "Jogo.h"

Jogo::Jogo() : 
	GG(),
	pJog1(NULL),
	fase_atual(NULL),
	estado_jogo(),
	pMenu(NULL)
{
	Ente::setGG(&GG);
	pMenu = new Menu;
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
}

void Jogo::executar()
{
	//FAZER
}

void Jogo::criarFase(int id_fase)
{
	if (fase_atual)
	{
		delete fase_atual;
		fase_atual = NULL;
	}
	 //FAZER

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
	//else if (novo_estado == 3)
		//SAIR

}

*/