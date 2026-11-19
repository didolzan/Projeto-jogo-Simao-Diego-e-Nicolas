#pragma once
#include <SFML/Graphics.hpp>
#include "Jogador.h"
using namespace Entidades;
using namespace Personagens;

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