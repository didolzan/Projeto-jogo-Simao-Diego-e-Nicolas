#pragma once
#include "Ente.h"
#include <cstddef>
#include <vector>
#include <SFML/Graphics.hpp>

class Jogo;

class Menu : public Ente
{
private:
	std::vector<sf::Text> opcoes;
	sf::Font fonte;
	Jogo* pJog;
	int opcaoSelec;
	bool soltouTecla;
	void atualizarTextoJogadores();
	void movCima();
	void movBaixo();
	void selecionar();
	

public:
	Menu(int id_t, Jogo* pJogo = NULL);
	~Menu();
	void executar();
};