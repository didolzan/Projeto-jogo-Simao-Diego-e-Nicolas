#include <SFML/Graphics.hpp>
#include "Gerenciador_Grafico.h"
#include "Gerenciador_Colisoes.h"
#include "Ente.h"
#include "Jogador.h"
#include "Caveira.h"
#include "Cidade_Abandonada.h"


using namespace Gerenciadores;
using namespace Entidades::Personagens;
using namespace Fases;

int main() 
{
    Gerenciador_Grafico gg;
    Ente::setGG(&gg);
        
    Jogador jogador;
    jogador.setPosicao(200.f, 500.f);

    Fase_1 fase(&jogador);
   
    while (gg.janelaAberta()) 
    {
        sf::Event evento;

        while (gg.getJanela()->pollEvent(evento))
            if (evento.type == sf::Event::Closed)
                gg.getJanela()->close();

       
        jogador.executar();
        fase.executar();

        if (jogador.getY() >= 500.f) 
        {
            jogador.setPosicao(jogador.getX(), 500.f);
            jogador.setNoChao(true);
        }

        gg.limparJanela();
        jogador.desenhar();
        fase.getPCaveira()->desenhar();
        gg.mostrarFrame();
    }

    return 0;
}