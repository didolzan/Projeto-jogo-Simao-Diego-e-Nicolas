#include "Entidade.h"

Entidade::Entidade(int identificacao, float pos_x, float pos_y):
	Ente(identificacao), posicao(pos_x, pos_y)
{ 
}
Entidade::~Entidade()
{
	posicao = sf::Vector2f(0, 0);
}
void Entidade::salvarDataBuffer()
{
	//FAZER
}
const sf::Vector2f& Entidade::getPosicao() const
{
	return posicao;
}
void Entidade::setPosicao(sf::Vector2f pos)
{
	posicao = pos;
}
const sf::RectangleShape Entidade::getCorpo() const
{
	return corpo;
}
const float Entidade::getX() const
{
	return posicao.x;
}
const float Entidade::getY() const
{
	return posicao.y;
}