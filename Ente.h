#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include "Gerenciador_Grafico.h"

class Ente
{
private:
	int id;
	Gerenciador_Grafico* pG
public:
	Ente();
	~Ente();
	virtual void executar() = 0;
	void setId(int id_recebido);
	void desenhar();
};