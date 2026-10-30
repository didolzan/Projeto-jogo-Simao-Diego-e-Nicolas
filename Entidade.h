#pragma once
#include "Ente.h"

class Entidade : public Ente
{
protected:
	int x;
	int y;
	//ostream buffer; (?)
	void salvarDataBuffer();
public:
	Entidade(int identificacao = -1, int pos_x = 0, int pos_y = 0);
	virtual ~Entidade();
	virtual void executar() = 0;
	virtual void salvar() = 0;
	const int getX() const;
	const int getY() const;
};
