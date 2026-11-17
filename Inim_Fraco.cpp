#include "Inim_Fraco.h"

Inim_Fraco::Inim_Fraco(int identificacao, int pos_x, int pos_y, int hp, int nMal, int tam, bool v) :
	Inimigo(identificacao, pos_x, pos_y, hp, nMal, v), tamanho(tam)
{
}
Inim_Fraco::~Inim_Fraco()
{
	nivel_maldade = 0;
	vivo = false;
}
void Inim_Fraco::executar()
{
	//FAZER
}
void Inim_Fraco::danificar()
{
	//FAZER
}
void Inim_Fraco::salvar()
{
	//FAZER
}
const int Inim_Fraco::getTamanho() const
{
	return tamanho;
}