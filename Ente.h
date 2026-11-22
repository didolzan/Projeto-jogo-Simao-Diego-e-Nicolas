#pragma once

#include <SFML/Graphics.hpp>
#include "Gerenciador_Grafico.h"

class Ente 
{
private:
    static int cont_id;

protected:
    int id;
    int id_tipo;
    sf::Sprite sprite;
    static Gerenciadores::Gerenciador_Grafico* pGG;

public:
    Ente(int id_t = 0);
    virtual ~Ente();

    virtual void executar() = 0;
    virtual void desenhar();

    static void setGG(Gerenciadores::Gerenciador_Grafico* pG);
    sf::Sprite* getSprite();
    void carregarTextura(int idTextura);
    const int getId() const;
    const int getIdTipo() const;
};