#include "Inimigo.h"

Inimigo::Inimigo(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, bool v = false) :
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