#pragma once
#include "Ente.h"
#include <cstddef>
#include <vector>
#include <SFML/Graphics.hpp>

class Jogo;

class Menu : public Ente
{
private:
	std::vector<sf::Text> opcoes;
	std::vector<sf::Text> textos;
	sf::Font fonte;
	Jogo* pJog;
	const float LARGURA_J;
	const float ESPACAMENTO;
	const int TAMANHO_OPCAO;
	int opcaoSelec;
	int estado;
	bool soltouTecla;
	void atualizarTextoJogadores();
	void movCima();
	void movBaixo();
	void selecionar();
	sf::Text montarTexto(const sf::String& conteudo, unsigned int tamanho, float altura);
	

public:
	Menu(int id_t, Jogo* pJogo = NULL, int est = 0);
	~Menu();
	void configurarFimDaFase(int fase, bool prox, int pontos1, int pontos2);
	void executar();
};