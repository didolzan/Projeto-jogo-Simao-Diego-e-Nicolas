#pragma once
#include "Ente.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <ostream>
#include <sstream>
#include <fstream>
#include <cmath>

using namespace std;

namespace Entidades 
{
    class Entidade : public Ente 
    {
    protected:
        float x;
        float y;
        sf::RectangleShape corpo;
        ostringstream buffer;
        sf::Vector2f velocidade;
        sf::Vector2f velocidadesMaximas;
        static const float gravidade;
        bool ativo;

        virtual void salvarDataBuffer();
        void aplicarGravidade();
        void resistirGravidade();

    public:
        Entidade(bool atv = false);
        virtual ~Entidade();

        virtual void executar() = 0;
        virtual void salvar() = 0;

        const float getX() const;
        const float getY() const;
        const sf::RectangleShape getCorpo() const;
        void setPosicao(float x, float y);
        const sf::Vector2f getVelocidades() const;
        void setVelocidadeY(float vy);
        void setVelocidadeX(float vx);
        const bool getAtivo() const;
        void setAtivo(bool a);
    };

} 
