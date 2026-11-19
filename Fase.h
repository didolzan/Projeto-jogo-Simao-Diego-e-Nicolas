#pragma once
#include "Ente.h"
#include "Lista_Entidades.h"
#include "Gerenciador_Colisoes.h"
#include "Jogador.h"
#include "Caveira.h"

using namespace Gerenciadores;
using namespace Entidades::Personagens;

namespace Fases
{
	class Fase : public Ente
	{
	protected:
		//Lista_Entidades lista_ents;
		Gerenciador_Colisoes GC;
		Caveira* pCaveira;
		void criarCaveiras();
		void criarPlataformas();
		void criarCenario();
		virtual void criarInimigos() = 0;
		virtual void criarObstaculos() = 0;
		
	public:
		Fase();
		Fase(Jogador* jogador);
		~Fase();
		virtual void executar();
		Caveira* getPCaveira(); //solução momentânea
		
	};
}