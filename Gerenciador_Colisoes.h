#pragma once
#include <vector>
#include <list>
#include <set>
#include <SFML/Graphics.hpp>
#include <cmath>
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
        vector <Jogador*> LJs;
        const sf::RectangleShape* pChao;

        const bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
        const bool verificarColisao(Entidade* pE, const sf::RectangleShape* pC) const;
        void tratarColisoesJogsObstacs();
        void tratarColisoesJogsInimgs();
        void tratarColisoesJogsProjeteis();
        void tratarColisoesJogsLimitesFase();
        void tratarColisoesInimgsLimitesFase();
		void tratarColisoesInimigsObstacs();
        void tratarColisoesProjeteisLimitesFase();

    public:
        Gerenciador_Colisoes();
        ~Gerenciador_Colisoes();

        void incluirInimigo(Inimigo* pi);
        void incluirObstaculo(Obstaculo* po);
        void incluirProjetil(Magia* pj);
        void executar();
        void removerObstaculo(Obstaculo* po);
        void removerProjetil(Magia* pj);
        void incluirJogador(Jogador* pJ);
        void setChao(const sf::RectangleShape* pC);
        void limparListas();
    };
}