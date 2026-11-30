#include <SFML/Graphics.hpp>
#include <stdexcept>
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
    try
    {
        Jogo jogo;
        jogo.executar();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erro critico na execucao: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}