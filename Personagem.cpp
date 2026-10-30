#include "Personagem.h"

Personagem::Personagem(int identificacao, int pos_x, int pos_y, int hp, int pod, bool v) :
	Entidade(identificacao, pos_x, pos_y), hit_points(hp), poder(pod), vivo(v)
{
}
Personagem::~Personagem()
{
	hit_points = 0;
	vivo = false;
	poder = 0;
}
void Personagem::salvarDataBuffer()
{
	//FAZER
}
const int Personagem::getHP() const
{
	return hit_points;
}
const int Personagem::getPoder() const
{
	return poder;
}
const bool Personagem::getVivo() const
{
	return vivo;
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