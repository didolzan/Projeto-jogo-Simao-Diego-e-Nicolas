#pragma once
#include "Ente.h"

class Entidade : public Ente
{
protected:
	sf::Vector2f posicao;
	sf::RectangleShape corpo;
	//ostream buffer; (?)
	void salvarDataBuffer();
public:
	Entidade(int identificacao = -1, float pos_x = 0, float pos_y = 0);
	virtual ~Entidade();
	virtual void executar() = 0;
	virtual void salvar() = 0;
	const sf::Vector2f& getPosicao() const;
	void setPosicao(sf::Vector2f pos);
	const sf::RectangleShape getCorpo() const;
	const float getX() const;
	const float getY() const;
};
