#include "Menu.h"
#include "Jogo.h"
#include <iostream>
#include <cstddef>

Menu::Menu(int id_t, Jogo* pJogo) : 
	Ente(id_t),
	opcoes(),
	fonte(),
	pJog (pJogo),
	opcaoSelec(0),
	soltouTecla(false)
{
	const float LARGURA_J = 1280;
	const float ALTURA_BASE = 200;
	const float ESPACAMENTO = 100;
	const int NUM_OPCOES = 4;
	const char* CAMINHO_FONTE = "C:/Windows/Fonts/arial.ttf";
	const char* TEXTO[NUM_OPCOES] = { "Fase 1 - Cidade Abandonada", "Fase 2 - Masmorra", "Jogadores: 1", "Sair"};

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
	pJog = NULL;
	opcoes.clear();
}

void Menu::atualizarTextoJogadores()
{
	//função que atualiza o texto que aparece no menu quando troca o numero de players
	const float LARGURA_J = 1280;
	if (pJog->getNumJogadores() == 2)
		opcoes[2].setString("Jogadores: 2");
	else
		opcoes[2].setString("Jogadores: 1");
	sf::FloatRect bordas = opcoes[2].getLocalBounds();
	opcoes[2].setPosition((LARGURA_J - bordas.width) / 2, opcoes[2].getPosition().y);
}
void Menu::movCima()
{
	opcaoSelec--;
	if (opcaoSelec < 0)
		opcaoSelec = 3;
}

void Menu::movBaixo()
{
	opcaoSelec++;
	if (opcaoSelec > 3)
		opcaoSelec = 0;

}

void Menu::selecionar()
{
	if (opcaoSelec == 0)
	{
		pJog->mudarEstado(1);
	}
	else if (opcaoSelec == 1)
	{
		pJog->mudarEstado(2);
	}
	else if (opcaoSelec == 2)
	{
		if (pJog->getNumJogadores() == 1)
			pJog->setNumJogadores(2);
		else
			pJog->setNumJogadores(1);
		atualizarTextoJogadores();
	}
	else if (opcaoSelec == 3)
	{
		pJog->mudarEstado(3);
	}

}

void Menu::executar()
{
	bool cima = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	bool baixo = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
	bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter);
	if (cima || baixo || enter) // essa parte é pra evitar que segurar a tecla fique fazendo muitas chamadas por segundo, com isso funciona só no apertar da tecla, e não segurando
	{
		if (soltouTecla)
		{
			soltouTecla = false;
			if (cima)
				movCima();
			else if (baixo)
				movBaixo();
			else
				selecionar();
		}
	}
	else
		soltouTecla = true;

	sf::RenderWindow* janela = pGG->getJanela();

	for (int i = 0; i < 4; i++)
	{
		if (i == opcaoSelec)
			opcoes[i].setFillColor(sf::Color::Red);
		else
			opcoes[i].setFillColor(sf::Color::White);

		janela->draw(opcoes[i]);
	}


}
