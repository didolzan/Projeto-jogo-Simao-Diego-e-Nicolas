#pragma once

#include <vector>
#include <list>
#include <set>
#include <SFML/Graphics.hpp>
#include "Entidade.h"
#include "Jogador.h"
#include "Inimigo.h"
#include "Obstaculo.h"
#include "Magia.h"

using namespace Entidades;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

namespace Gerenciadores
{
    class Gerenciador_Colisoes
    {
    private:
        std::vector<Inimigo*> LIs;
        std::list<Obstaculo*> LOs;
        std::set<Magia*> LPs;
        Jogador* pJog1;

        const bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
        void tratarColisoesJogsObstacs();
        void tratarColisoesJogsInimgs();
        void tratarColisoesJogsProjeteis();

    public:
        Gerenciador_Colisoes();
        ~Gerenciador_Colisoes();

        void tratarColisoesInimigsObstacs();
        void incluirInimigo(Inimigo* pi);
        void incluirObstaculo(Obstaculo* po);
        void incluirProjetil(Magia* pj);
        void executar();
        void removerInimigo(Inimigo* pi);
        void removerObstaculo(Obstaculo* po);
        void removerProjetil(Magia* pj);
        void setJogador(Jogador* pJ);
        void limparListas();
    };
}