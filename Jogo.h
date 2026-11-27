#pragma once
#include "Gerenciador_Grafico.h"
#include "Jogador.h"
#include "Menu.h"
#include "Fase.h"
#include "Cidade_Abandonada.h"
#include "Masmorra.h"

using namespace Gerenciadores;
using namespace Entidades::Personagens;
using namespace Fases;

class Jogo
{
private:
	Gerenciador_Grafico GG;
	Jogador* pJog1;
	Jogador* pJog2;
	Fase* fase_atual;
	int estado_jogo;
	int numJogadores;
	Menu* pMenu;
	Menu* pMenuFim;
	int fase_concluida;
	void zerarPontos();
	void restaurarVidas();
	bool jogadoresMortos();
public:
	Jogo();
	~Jogo();
	void executar();
	void criarFase(int id_fase);
	void mudarEstado(int novo_estado);
	void proxFase();
	void setNumJogadores(int num);
	const int getNumJogadores() const;

};