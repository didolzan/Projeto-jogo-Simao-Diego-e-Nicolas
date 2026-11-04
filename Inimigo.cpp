#pragma once
#include "Inimigo.h"

Inimigo::Inimigo(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, bool v = false) :
	Entidade(identificacao, pos_x, pos_y), hit_points(hp), vivo(v)
{
}
~Inimigo();
{
	nivel_maldade = 0;
	vivo = false;
}
void salvarDataBuffer();
{
	//FAZER
}
void mover(int deslocamento_x, int deslocamento_y); 
{
	//FAZER
}
const int getMaldade() const;
{
	return nivel_maldade;
}