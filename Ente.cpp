#include "Ente.h"

Ente::Ente(int identificacao) :
	id(identificacao), pGG(NULL)
{ }
Ente::~Ente()
{
	pGG = NULL;
	id = -1;
}
void Ente::desenhar()
{
	//FAZER
}

const int Ente::getId() const
{
	return id;
}