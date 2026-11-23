#pragma once
#include "Ente.h"
#include <SFML/Graphics.hpp>
#include <ostream>
#include <sstream>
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
        ostream buffer;
        sf::Vector2f velocidade;
        sf::Vector2f velocidadesMaximas;
        static const float gravidade;
        bool ativo;

        void salvarDataBuffer();
        void aplicarGravidade();

    public:
        Entidade(int id_t = 0, float pos_x = 0, float pos_y = 0, bool atv = false);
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
