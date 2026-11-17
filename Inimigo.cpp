#include "Inimigo.h"

Inimigo::Inimigo(int identificacao, int pos_x, int pos_y, int hp, int nMal, bool v) :
	Personagem(identificacao, pos_x, pos_y, hp, v), nivel_maldade(nMal)
{
}
Inimigo::~Inimigo()
{
	nivel_maldade = 0;
	vivo = false;
}
void Inimigo::salvarDataBuffer()
{
	//FAZER
}
void Inimigo::mover(int deslocamento_x, int deslocamento_y)
{
	//FAZER
}
const int Inimigo::getMaldade() const
{
	return nivel_maldade;
}