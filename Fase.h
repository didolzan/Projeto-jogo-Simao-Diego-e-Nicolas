#pragma once
#include <vector>
#include "Ente.h"
#include "Lista_Entidades.h"
#include "Gerenciador_Colisoes.h"
#include "Jogador.h"
#include "Caveira.h"
#include "Lobo.h"
#include "Plataforma.h"
#include "Teia.h"
#include "Espinho.h"
#include "Mago.h"
#include "Magia.h"
#include "Constantes_Tamanho.h"

using namespace Constantes;
using namespace std;
using namespace Gerenciadores;
using namespace Entidades::Personagens;
using namespace Entidades::Obstaculos;
using namespace Listas;

namespace Fases
{
	class Fase : public Ente
	{
	protected:
		Lista_Entidades lista_ents;
		Gerenciador_Colisoes GC;
		sf::RectangleShape chao;
		sf::RectangleShape porta;
		sf::Sprite fundo;
		Jogador* pJog1;
		Jogador* pJog2;
		vector<Plataforma*> plataformas;

		const int maxCaveiras;
		const int maxPlataformas;
		bool terminou;

		void verificarFim();
		void criarCaveiras();
		void criarPlataformas();
		void criarCenario();
		void desenharCenario();
		void configurarFundo(int idTextura);
		virtual void criarInimigos() = 0;
		virtual void criarObstaculos() = 0;

	public:
		Fase();
		Fase(Jogador* jogador, Jogador* jogador2 = NULL);
		~Fase();
		virtual void executar();
		const int getMaxCaveiras() const;
		const int getMaxPlataformas() const;
		const bool getTerminou() const;
		void incluirProjetil(Magia* pMag);
		void salvar();
		void carregar();
	};
}