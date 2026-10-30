#include "Entidade.h"

Entidade::Entidade(int identificacao, int pos_x, int pos_y):
	Ente(identificacao), x(pos_x), y(pos_y)
{ }
Entidade::~Entidade()
{
	x = 0;
	y = 0;
}
void Entidade::salvarDataBuffer()
{
	//FAZER
}
const int Entidade::getX() const
{
	return x;
}
const int Entidade::getY() const
{
	return y;
}