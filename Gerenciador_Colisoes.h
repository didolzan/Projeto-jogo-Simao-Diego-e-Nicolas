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
using namespace std;

using namespace Entidades;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;

namespace Gerenciadores
{
    class Gerenciador_Colisoes
    {
    private:
        vector<Inimigo*> LIs;
        list<Obstaculo*> LOs;
        set<Magia*> LPs;
        Jogador* pJog1;
        const sf::RectangleShape* pChao;

        const bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
        const bool verificarColisao(Entidade* pE, const sf::RectangleShape* pC) const;
        void tratarColisoesJogsObstacs();
        void tratarColisoesJogsInimgs();
        void tratarColisoesJogsProjeteis();
        void tratarColisoesJogsChao();
        void tratarColisoesInimgsChao();
		void tratarColisoesInimigsObstacs();
        void tratarColisoesObstacsChao();

    public:
        Gerenciador_Colisoes();
        ~Gerenciador_Colisoes();

        void tratarColisoesInimigsObstacs();
        void incluirInimigo(Inimigo* pi);
        void incluirObstaculo(Obstaculo* po);
        void incluirProjetil(Magia* pj);
        void executar();
        void removerObstaculo(Obstaculo* po);
        void removerProjetil(Magia* pj);
        void setJogador(Jogador* pJ);
        void setChao(const sf::RectangleShape* pC);
        void limparListas();
    };
}