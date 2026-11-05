#include "Inim_Medio.h"

Inim_Medio::Inim_Medio(int identificacao = -1, int pos_x = 0, int pos_y = 0, int hp = 0, int nMal = 0, int tam = 0, bool v = false) :
	Inimigo(identificacao, pos_x, pos_y, hp, nMal, v), tamanho(tam)
{
}
Inim_Medio::~Inim_Medio()
{
	nivel_maldade = 0;
	vivo = false;
}
void Inim_Medio::executar()
{
	//FAZER
}
void Inim_Medio::danificar()
{
	//FAZER
}
void Inim_Medio::salvar()
{
	//FAZER
}
const int Inim_Medio::getTamanho() const
{
	return tamanho;
}