#include "Entidade.h"

namespace Entidades 
    { 

    Entidade::Entidade(bool atv) :
        Ente(),
        x(0.f),
        y(0.f),
        corpo(),
        buffer(),
        velocidade(0.f, 0.f),
        velocidadesMaximas(10.f, 15.f),
        ativo(atv)  
    {
    }

	const float Entidade::gravidade = 1.0f;

    Entidade::~Entidade() 
    {
    }

    void Entidade::salvarDataBuffer() 
    {
        buffer.str("");
        buffer << x << ' '<< y << ' ' << ativo << ' ' << velocidade.x << ' ' << velocidade.y << ' ';
    }

    void Entidade::aplicarGravidade() 
    {
        velocidade.y += gravidade;
        if (velocidade.y > velocidadesMaximas.y)
        {
            velocidade.y = velocidadesMaximas.y;
        }
    }
    void Entidade::resistirGravidade()
    {
        velocidade.y -= gravidade;
    }

    const float Entidade::getX() const 
    {
        return x;
    }

    const float Entidade::getY() const 
    {
        return y;
    }

    const sf::RectangleShape Entidade::getCorpo() const 
    {
        return corpo;
    }

    void Entidade::setPosicao(float x, float y) 
    {
        this->x = x;
        this->y = y;
        sprite.setPosition(x, y);
        corpo.setPosition(x, y);
    }

    const sf::Vector2f Entidade::getVelocidades() const
    {
        return velocidade;
    }

	void Entidade::setVelocidadeY(float vy)
	{
		velocidade.y = vy;
	}

	void Entidade::setVelocidadeX(float vx)
	{
		velocidade.x = vx;
	}

    const bool Entidade::getAtivo() const
    {
        return ativo;
    }

    void Entidade::setAtivo(bool a)
    {
        ativo = a;
    }
} 