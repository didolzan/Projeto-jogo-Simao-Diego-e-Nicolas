#include <stdio.h>
#include <stdlib.h>
#include <iostream>
using namespace std;

class Gerenciador_Grafico;

class Ente
{
protected:
	int id;
	Gerenciador_Grafico* pGG;
public:
	Ente(int identificacao = -1); //id padrao -1, para entes que nao pertencem as classes filhas (ente, menu, fase, etc)
	~Ente();
	virtual void executar() = 0;
	void desenhar();
	const int getId() const;
};