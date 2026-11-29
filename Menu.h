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
	Jogo* pJog;
	const float ESPACAMENTO;
	const int TAMANHO_OPCAO;
	int opcaoSelec;
	int estado;
	int jogadorNome;
	bool soltouTecla;
	bool soltouTeclaNome;
	bool temSave;
	string nomeDigitado;
	vector<string> rankNomes;
	vector<int> rankPontos;
	void atualizarTextoJogadores();
	void movCima();
	void movBaixo();
	void selecionar();
	sf::Text montarTexto(const sf::String& conteudo, unsigned int tamanho, float altura);
	

public:
	Menu(Jogo* pJogo = NULL, int est = 0);
	~Menu();
	void configurarFimDaFase(int fase, bool prox, int pontos1, int pontos2);
	void configurarPausa();
	void configurarNome(int jogador);
	void lerNome();
	void configurarRanking();
	void adicionarRanking(const string& nome, int pontos);
	void atualizarSave();
	void executar();
};