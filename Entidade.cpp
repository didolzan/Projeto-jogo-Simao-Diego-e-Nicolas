#include "Entidade.h"

namespace Entidades 
    { 

    Entidade::Entidade(int id_t, float pos_x, float pos_y, bool atv) :
        Ente(id_t),
        x(pos_x),
        y(pos_y),
        corpo(),
        buffer(NULL),
        velocidade(0.f, 0.f),
        velocidadesMaximas(10.f, 15.f),
        ativo(atv)  
    {
        if (pGG) 
        {
            sf::Texture* pTex = pGG->carregarTextura(id_tipo);
            if (pTex) 
            {
                sprite.setTexture(*pTex);
                sf::Vector2u tam = pTex->getSize();
                corpo.setSize(sf::Vector2f(static_cast<float>(tam.x), static_cast<float>(tam.y)));
            }
        }
    }

	const float Entidade::gravidade = 1.0f;

    Entidade::~Entidade() 
    {
    }

    void Entidade::salvarDataBuffer() 
    {
		//FAZER
    }

    void Entidade::aplicarGravidade() 
    {
        velocidade.y += gravidade;
        if (velocidade.y > velocidadesMaximas.y)
        {
            velocidade.y = velocidadesMaximas.y;
        }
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