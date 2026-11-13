#pragma once
#include "Ente.h"
#include <SFML/Graphics.hpp>

class Gerenciador_Grafico
{
private:
	sf::RenderWindow* pJanela;
public:
	Gerenciador_Grafico();
	~Gerenciador_Grafico();
	void desenharEnte(Ente* pE);
};