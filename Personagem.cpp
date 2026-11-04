#include "Personagem.h"

Personagem::Personagem(int identificacao, int pos_x, int pos_y, int hp, bool v) :
	Entidade(identificacao, pos_x, pos_y), hit_points(hp), vivo(v)
{
}
Personagem::~Personagem()
{
	hit_points = 0;
	vivo = false;
}
void Personagem::salvarDataBuffer()
{
	//FAZER
}
void Personagem::receberDano(int dano)
{
	hit_points -= dano;
	if (hit_points <= 0)
	{
		hit_points = 0;
		vivo = false;
	}
}
const int Personagem::getHP() const
{
	return hit_points;
}
const bool Personagem::getVivo() const
{
	return vivo;
}