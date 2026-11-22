#include "Ente.h"
using namespace Gerenciadores;

Gerenciador_Grafico* Ente::pGG = NULL;

Ente::Ente(int id_t) :
    id(cont_id++),
    id_tipo(id_t),
    sprite()
{
}

int Ente::cont_id = 0;

Ente::~Ente() 
{
}

void Ente::desenhar() 
{
    if (pGG) 
        pGG->desenharEnte(this);
}

void Ente::setGG(Gerenciador_Grafico* pG) 
{
    pGG = pG;
}

sf::Sprite* Ente::getSprite() 
{
    return &sprite;
}

const int Ente::getId() const 
{
    return id;
}

const int Ente::getIdTipo() const 
{
    return id_tipo;
}

void Ente::carregarTextura(int idTextura) 
{
    if (pGG) 
    {
        sf::Texture* pTex = pGG->carregarTextura(idTextura);
        if (pTex)
            sprite.setTexture(*pTex);
    }
}