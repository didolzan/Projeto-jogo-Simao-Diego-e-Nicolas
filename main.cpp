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

        gg.limparJanela();
        fase.executar();
        gg.mostrarFrame();
    }
    cout << "O jogador obteve " << jogador.getPontos() << " pontos." << endl;

    return 0;
}