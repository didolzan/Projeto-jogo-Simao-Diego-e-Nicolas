#pragma once
#include "Ente.h"
// existirá namespace geral?
class Menu : public Ente
{
private:
	std::vector<sf::Text> opcoes;
	sf::Font fonte;
	//Jogo* pJogo;
	int opcaoSelec;
	void Cima();
	void baixo();
	void selecionar();

public:
	Menu(int id_t);
	~Menu();
	void executar();
};