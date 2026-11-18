#include <SFML/Graphics.hpp>
#include "Gerenciador_Grafico.h"
#include "Gerenciador_Colisoes.h"
#include "Ente.h"
#include "Jogador.h"
#include "Caveira.h"

using namespace Gerenciadores;
using namespace Entidades::Personagens;

int main() 
{
    Gerenciador_Grafico gg;
    Ente::setGG(&gg);
        
	Gerenciador_Colisoes gc;

    Jogador jogador;
    jogador.setPosicao(200.f, 500.f);

    Caveira caveira;
    caveira.setPosicao(700.f, 500.f);
    caveira.setDistPatrulha(200.f);
    
    gc.setJogador(&jogador);
    gc.incluirInimigo(&caveira);

    while (gg.janelaAberta()) 
    {
        sf::Event evento;

        while (gg.getJanela()->pollEvent(evento))
            if (evento.type == sf::Event::Closed)
                gg.getJanela()->close();

        jogador.executar();
        caveira.executar();

      
        if (jogador.getY() >= 500.f) 
        {
            jogador.setPosicao(jogador.getX(), 500.f);
            jogador.setNoChao(true);
        }

        if (caveira.getY() >= 500.f) 
        {
            caveira.setPosicao(caveira.getX(), 500.f);
            caveira.setNoChao(true);
        }
		gc.executar();

        gg.limparJanela();

        jogador.desenhar();
        caveira.desenhar();

        gg.mostrarFrame();
    }

    return 0;
}