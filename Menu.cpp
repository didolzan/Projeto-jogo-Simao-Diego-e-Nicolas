#include "Menu.h"
#include "Jogo.h"
#include "Constantes_Tamanho.h"
#include <iostream>
#include <cstddef>

Menu::Menu(int id_t, Jogo* pJogo, int est) :
	Ente(id_t),
	opcoes(),
	textos(),
	fonte(),
	pJog(pJogo),
	opcaoSelec(0),
	soltouTecla(false),
	estado(est),
	ESPACAMENTO(100),
	TAMANHO_OPCAO(50)
{
	const float ALTURA_BASE = 200;
	const int NUM_OPCOES = 4;
	const char* CAMINHO_FONTE = "C:/Windows/Fonts/arial.ttf";
	const char* TEXTO[NUM_OPCOES] = { "Fase 1 - Cidade Abandonada", "Fase 2 - Masmorra", "Jogadores: 1", "Sair" };

	if (!fonte.loadFromFile(CAMINHO_FONTE))
	{
		cout << "ERRO: endereço de fonte incorreto em Menu::Menu()" << endl;
	}

	if (estado == 0)
	{
		for (int i = 0; i < NUM_OPCOES; i++)
			opcoes.push_back(montarTexto(sf::String(TEXTO[i]), TAMANHO_OPCAO, ALTURA_BASE + i * ESPACAMENTO));
	}
}
Menu::~Menu()
{
	pJog = NULL;
	opcoes.clear();
	textos.clear();
}

sf::Text Menu::montarTexto(const sf::String& conteudo, unsigned int tamanho, float altura)
{
	sf::Text texto(conteudo, fonte, tamanho);
	sf::FloatRect bordas = texto.getLocalBounds();
	texto.setPosition((Constantes::LARGURA_J - bordas.width) / 2, altura);
	return texto;
}

void Menu::configurarFimDaFase(int fase, bool prox, int pontos1, int pontos2)
{
	const float ALTURA_TITULO = 120;
	const float ALTURA_PONTOS = 240;
	const float ESPACAMENTO_PONTOS = 55;
	const float ALTURA_OPCOES = 420;

	textos.clear();
	opcoes.clear();
	opcaoSelec = 0;
	soltouTecla = false; // só aceita uma tecla depois de soltar as que estavam apertadas quando a fase acabou

	sf::Text txtTitulo = montarTexto( fase > 0 ? "Fase Vencida!" : "Fim de Jogo!", 60, ALTURA_TITULO);
	txtTitulo.setFillColor(sf::Color::Yellow);
	textos.push_back(txtTitulo);

	std::ostringstream linha1;
	if (pontos2 < 0)
		linha1 << "Pontos: " << pontos1;
	else
		linha1 << "Jogador 1: " << pontos1 << " pontos";
	textos.push_back(montarTexto(sf::String(linha1.str()), 36, ALTURA_PONTOS));

	if (pontos2 >= 0)
	{
		std::ostringstream linha2;
		linha2 << "Jogador 2: " << pontos2 << " pontos";
		textos.push_back(montarTexto(sf::String(linha2.str()), 36, ALTURA_PONTOS + ESPACAMENTO_PONTOS));
	}

	opcoes.push_back(montarTexto(sf::String("Menu Inicial"), TAMANHO_OPCAO, ALTURA_OPCOES));

	if (prox)
		opcoes.push_back(montarTexto(sf::String("Jogar Fase 2"), TAMANHO_OPCAO, ALTURA_OPCOES + opcoes.size() * ESPACAMENTO));
}


void Menu::atualizarTextoJogadores()
{
	//função que atualiza o texto que aparece no menu quando troca o numero de players
	if (pJog->getNumJogadores() == 2)
		opcoes[2].setString("Jogadores: 2");
	else
		opcoes[2].setString("Jogadores: 1");
	sf::FloatRect bordas = opcoes[2].getLocalBounds();
	opcoes[2].setPosition((Constantes::LARGURA_J - bordas.width) / 2, opcoes[2].getPosition().y);
}
void Menu::movCima()
{
	opcaoSelec--;
	if (opcaoSelec < 0)
		opcaoSelec = opcoes.size() - 1;
}

void Menu::movBaixo()
{
	opcaoSelec++;
	if (opcaoSelec >= (int)opcoes.size())
		opcaoSelec = 0;

}

void Menu::selecionar()
{
	if (estado == 4)
	{
		if (opcaoSelec == 0)
			pJog->mudarEstado(0);
		else
			pJog->proxFase();
		return; // obrigatório para que o menu de fim não tente usar os comandos do menu base
	}

	if (opcaoSelec == 0)
	{
		pJog->mudarEstado(1);
	}
	else if (opcaoSelec == 1)
	{
		pJog->mudarEstado(2);
	}
	else if (opcaoSelec == 2)
	{
		if (pJog->getNumJogadores() == 1)
			pJog->setNumJogadores(2);
		else
			pJog->setNumJogadores(1);
		atualizarTextoJogadores();
	}
	else if (opcaoSelec == 3)
	{
		pJog->mudarEstado(3);
	}

}



void Menu::executar()
{
	bool cima = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	bool baixo = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
	bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter);
	if (cima || baixo || enter) // essa parte é pra evitar que segurar a tecla fique fazendo muitas chamadas por segundo, com isso funciona só no apertar da tecla, e não segurando
	{
		if (soltouTecla)
		{
			soltouTecla = false;
			if (cima)
				movCima();
			else if (baixo)
				movBaixo();
			else
				selecionar();
		}
	}
	else
		soltouTecla = true;

	sf::RenderWindow* janela = pGG->getJanela();

	for (int i = 0; i < textos.size(); i++)
		janela->draw(textos[i]);

	for (int i = 0; i < opcoes.size(); i++)
	{
		if (i == opcaoSelec)
			opcoes[i].setFillColor(sf::Color::Red);
		else
			opcoes[i].setFillColor(sf::Color::White);

		janela->draw(opcoes[i]);
	}


}
