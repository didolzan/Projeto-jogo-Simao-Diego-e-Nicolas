#pragma once
#include <SFML/Graphics.hpp>
#include "Jogador.h"
class Principal 
{
	private:
		sf::RenderWindow window;
		Jogador pJog1;
	public:
		Principal();
		~Principal();
		void executar();
};