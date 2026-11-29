#pragma once
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <iostream>
#include <cstddef>
using namespace std;

class Ente;

namespace Gerenciadores 
{
    class Gerenciador_Grafico 
    {
    private:
        sf::RenderWindow* janela;
        map<int, sf::Texture*> mapaTexturas;
        sf::Font fonte;

    public:
        Gerenciador_Grafico();
        ~Gerenciador_Grafico();

        void desenharEnte(Ente* pE);
        void desenharElemento(const sf::Drawable& elemento);
        sf::Texture* carregarTextura(int caminho);
        bool janelaAberta();
        void limparJanela();
        void mostrarFrame();

        
        sf::RenderWindow* getJanela();
        sf::Font* getFonte();
    };
}