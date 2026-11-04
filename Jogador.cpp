#include "Jogador.h"

Jogador::Jogador(int identificacao, int pos_x, int pos_y, int hp, int pod, bool v) :
	Personagem(identificacao, pos_x, pos_y, hp, v), pontos(0)
{
}
Jogador::~Jogador()
{
	poder = 0;
	vivo = false;
}
void Jogador::executar()
{
	//FAZER
}
void Jogador::salvar()
{
	//FAZER
}
void Jogador::mover(int deslocamento_x, int deslocamento_y)
{
	//FAZER
}
const int Jogador::getPontos() const
{
	return pontos;
}
const int Personagem::getPoder() const
{
	return poder;
}
