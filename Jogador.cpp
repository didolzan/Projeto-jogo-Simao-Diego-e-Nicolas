#include "Jogador.h"
#include <SFML/Graphics.hpp>

Jogador::Jogador(int identificacao, int pos_x, int pos_y, int hp, int pod, bool v) :
	Personagem(identificacao, pos_x, pos_y, hp, v), pontos(0)
{
	corpo.setSize(sf::Vector2f(50, 50));
	corpo.setFillColor(sf::Color::Green);
	corpo.setPosition(posicao);
}
Jogador::Jogador(sf::Vector2f pos) : 
	Jogador(1)
{
	setPosicao(pos);
	corpo.setPosition(posicao);

}
Jogador::~Jogador()
{
	poder = 0;
	vivo = false;
}
void Jogador::executar()
{
	mover();
}
void Jogador::salvar()
{
	//FAZER
}
void Jogador::mover()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		corpo.move(-1, 0);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		corpo.move(1, 0);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		corpo.move(0, 1);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		pular();
	}
}
void Jogador::pular()
{
	//FAZER
}
const int Jogador::getPontos() const
{
	return pontos;
}
const int Jogador::getPoder() const
{
	return poder;
}
