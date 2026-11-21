/*

#include "Menu.h"
#include <iostream>
#include <cstddef>

Menu::Menu(int id_t) : 
	Ente(id_t),
	opcoes(),
	fonte(),
	opcaoSelec(0)
{
	const float LARGURA_J = 1280;
	const float ALTURA_BASE = 200;
	const float ESPACAMENTO = 100;
	const int NUM_OPCOES = 3;
	const char* CAMINHO_FONTE = "C:/Windows/Fonts/arial.ttf";
	const char* TEXTO[NUM_OPCOES] = { "Fase 1 - Cidade Abandonada", "Fase 2 - Masmorra", "Sair"};

	if (!fonte.loadFromFile(CAMINHO_FONTE))
	{
		cout << "ERRO: endereço de fonte incorreto em Menu::Menu()" << endl;
	}
	for (int i = 0; i < NUM_OPCOES; i++)
	{
		sf::Text texto(TEXTO[i], fonte, 50);
		sf::FloatRect bordas = texto.getLocalBounds();
		texto.setPosition((LARGURA_J - bordas.width) / 2, ALTURA_BASE + i * ESPACAMENTO);
		opcoes.push_back(texto);

	}
}

Menu::~Menu()
{
	//pJogo = NULL;
	opcoes.clear();
}

void Menu::Cima()
{
	opcaoSelec--;
	if (opcaoSelec < 0)
		opcaoSelec = 2;
}

void Menu::baixo()
{
	opcaoSelec--;
	if (opcaoSelec > 2)
		opcaoSelec = 0;

}

void Menu::selecionar()
{
	if (opcaoSelec == 0)
	{
		//FASE 1
	}
	else if (opcaoSelec == 1)
	{
		//FASE 2
	}
	else if (opcaoSelec == 2)
	{
		//SAIR
	}

}

void Menu::executar()
{
	//FAZER
}
*/