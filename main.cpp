#include <SFML/Graphics.hpp>
#include "Gerenciador_Grafico.h"
#include "Gerenciador_Colisoes.h"
#include "Ente.h"
#include "Jogador.h"
#include "Caveira.h"
#include "Cidade_Abandonada.h"
#include "Jogo.h"

using namespace Gerenciadores;
using namespace Entidades::Personagens;
using namespace Fases;

int main() 
{
    Jogo jogo;
    jogo.executar();

    return 0;
}