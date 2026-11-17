#include "Ente.h"

Gerenciador_Grafico* Ente::pGG = NULL; // Definição do atributo estático

Ente::Ente(int identificacao) :
	id(identificacao)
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

void Ente::setGG(Gerenciador_Grafico* pG)
{
	Ente::pGG = pG;
}
