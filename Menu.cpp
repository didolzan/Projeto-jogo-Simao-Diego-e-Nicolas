#include "Menu.h"
#include "Jogo.h"
#include "Constantes_Tamanho.h"
#include <iostream>
#include <cstddef>
#include <fstream>

Menu::Menu(Jogo* pJogo, int est) :
	opcoes(),
	textos(),
	pJog(pJogo),
	opcaoSelec(0),
	soltouTecla(false),
	soltouTeclaNome(false),
	estado(est),
	ESPACAMENTO(120),
	TAMANHO_OPCAO(50),
	temSave(false),
	nomeDigitado(""),
	jogadorNome(1),
	rankNomes(),
	rankPontos()
{
	const float ALTURA_BASE = 200;
	const int NUM_OPCOES = 7;
	const char* TEXTO[NUM_OPCOES] = { "Fase 1 - Cidade Abandonada", "Fase 2 - Masmorra", "Jogadores: 1", "Nome", "Continuar", "Ranking", "Sair" };

	if (estado == 0)
	{
		sf::Text txtTitulo = montarTexto("Reinos e Espadas", 60, 40); // titulo, não é uma opcao
		txtTitulo.setFillColor(sf::Color::Yellow);
		textos.push_back(txtTitulo);

		for (int i = 0; i < NUM_OPCOES; i++)
			opcoes.push_back(montarTexto(sf::String(TEXTO[i]), TAMANHO_OPCAO, ALTURA_BASE + i * ESPACAMENTO));
		atualizarTextoJogadores();
	}
	
	if (estado == 8)
	{
		ifstream arquivo("Saves/Ranking.txt");
		string nome;
		int pontos;
		while (rankNomes.size() < 5 && arquivo >> pontos >> nome)
		{
			rankNomes.push_back(nome);
			rankPontos.push_back(pontos);
		}
	}
}
Menu::~Menu()
{
	pJog = NULL;
	opcoes.clear();
	textos.clear();
}

sf::Text Menu::montarTexto(const sf::String& conteudo, unsigned int tam, float alt)
{
	sf::Text texto;
	if (pGG && pGG->getFonte())
	{
		texto.setFont(*(pGG->getFonte()));
		texto.setString(conteudo);
		texto.setCharacterSize(tam);
		sf::FloatRect bordas = texto.getLocalBounds();
		texto.setPosition((Constantes::LARGURA_J - bordas.width) / 2, alt);
	}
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
		linha1 << pJog->getNome(1) << ": " << pontos1 << " pontos";
	textos.push_back(montarTexto(sf::String(linha1.str()), 36, ALTURA_PONTOS));

	if (pontos2 >= 0)
	{
		std::ostringstream linha2;
		linha2 << pJog->getNome(2) << ": " << pontos2 << " pontos";
		textos.push_back(montarTexto(sf::String(linha2.str()), 36, ALTURA_PONTOS + ESPACAMENTO_PONTOS));
	}

	opcoes.push_back(montarTexto(sf::String("Menu Inicial"), TAMANHO_OPCAO, ALTURA_OPCOES));

	if (prox)
		opcoes.push_back(montarTexto(sf::String("Jogar Fase 2"), TAMANHO_OPCAO, ALTURA_OPCOES + opcoes.size() * ESPACAMENTO));
}

void Menu::configurarPausa()
{
	const float ALTURA_TITULO = 160;
	const float ALTURA_OPCOES = 340;
	const char* TEXTO[3] = { "Continuar", "Salvar", "Sair" };

	textos.clear();
	opcoes.clear();
	opcaoSelec = 0;
	soltouTecla = false; // so aceita uma tecla depois de soltar as que estavam apertadas

	sf::Text txtTitulo = montarTexto("Jogo Pausado", 60, ALTURA_TITULO);
	txtTitulo.setFillColor(sf::Color::Yellow);
	textos.push_back(txtTitulo);

	for (int i = 0; i < 3; i++)
		opcoes.push_back(montarTexto(sf::String(TEXTO[i]), TAMANHO_OPCAO, ALTURA_OPCOES + i * ESPACAMENTO));
}

void Menu::configurarNome(int jogador) //função da tela de pedir os nomes
{
	textos.clear();
	opcoes.clear();
	opcaoSelec = 0;
	soltouTecla = false;
	jogadorNome = jogador;
	nomeDigitado = "";
	soltouTeclaNome = false;

	std::ostringstream titulo;
	titulo << "Nome do Jogador " << jogador;
	sf::Text txtTitulo = montarTexto(sf::String(titulo.str()), 60, 160);
	txtTitulo.setFillColor(sf::Color::Yellow);
	textos.push_back(txtTitulo);
	textos.push_back(montarTexto("_", TAMANHO_OPCAO, 320)); //nome, atualizado por lerNome
	textos.push_back(montarTexto("Enter confirma", 30, 460));
}

void Menu::lerNome()
{
	const unsigned int MAX_NOME = 12;
	bool shift = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
	int apertada = -1;

	for (int k = 0; k < sf::Keyboard::KeyCount && apertada < 0; k++)
	{
		bool util = (k >= sf::Keyboard::A && k <= sf::Keyboard::Z) || (k >= sf::Keyboard::Num0 && k <= sf::Keyboard::Num9)
			|| (k >= sf::Keyboard::Numpad0 && k <= sf::Keyboard::Numpad9) || k == sf::Keyboard::BackSpace; // define se a tecla apertada é util ou nao
		if (util && sf::Keyboard::isKeyPressed((sf::Keyboard::Key)k))
			apertada = k;
	}

	if (apertada < 0)
		soltouTeclaNome = true; // so aceita digitacao se soltou a tecla anterior
	else if (soltouTeclaNome)
	{
		soltouTeclaNome = false;
		if (apertada == sf::Keyboard::BackSpace)
		{
			if (!nomeDigitado.empty())
				nomeDigitado.erase(nomeDigitado.size() - 1);
		}
		else if (nomeDigitado.size() < MAX_NOME)
		{
			if (apertada <= sf::Keyboard::Z)
				nomeDigitado += (char)((shift ? 'A' : 'a') + (apertada - sf::Keyboard::A));
			else if (apertada <= sf::Keyboard::Num9)
				nomeDigitado += (char)('0' + (apertada - sf::Keyboard::Num0));
			else
				nomeDigitado += (char)('0' + (apertada - sf::Keyboard::Numpad0));
		}
		textos[1] = montarTexto(sf::String(nomeDigitado + "_"), TAMANHO_OPCAO, 320);
	}

}

void Menu::configurarRanking()
{
	textos.clear();
	opcoes.clear();
	opcaoSelec = 0;
	soltouTecla = false;

	sf::Text txtTitulo = montarTexto("Ranking", 60, 100);
	txtTitulo.setFillColor(sf::Color::Yellow);
	textos.push_back(txtTitulo);

	for (int i = 0; i < 5; i++)
	{
		std::ostringstream linha;
		linha << (i + 1) << ". ";
		if (i < (int)rankNomes.size())
			linha << rankNomes[i] << " - " << rankPontos[i];
		else
			linha << "---";
		textos.push_back(montarTexto(sf::String(linha.str()), 40, 220 + i * 70));
	} 

	opcoes.push_back(montarTexto("Voltar", TAMANHO_OPCAO, 620));
}

void Menu::adicionarRanking(const string& nome, int pontos)
{
	if (pontos <= 0)
		return;

	int pos = 0;
	while (pos < (int)rankPontos.size() && rankPontos[pos] >= pontos)
		pos++;

	if (pos >= 5)
		return;

	rankNomes.insert(rankNomes.begin() + pos, nome);
	rankPontos.insert(rankPontos.begin() + pos, pontos);
	if (rankNomes.size() > 5)
	{
		rankNomes.pop_back();
		rankPontos.pop_back();
	}

	ofstream arquivo("Saves/Ranking.txt", ios::trunc);
	for (int i = 0; i < (int)rankNomes.size(); i++)
		arquivo << rankPontos[i] << ' ' << rankNomes[i] << endl;
}

void Menu::atualizarSave()
{
	temSave = (pJog != NULL && pJog->existeSave());
	if (estado == 0 && pJog != NULL && opcoes.size() > 2)
		atualizarTextoJogadores(); // só pra atualizar o numero de jogares se carregou um save diferente do que estava antes
}

void Menu::atualizarTextoJogadores()
{
	//função que atualiza o texto que aparece no menu quando troca o numero de players, e quando é colocado/trocado nomes dos players
	if (pJog->getNumJogadores() == 2)
	{
		opcoes[2].setString("Jogadores: 2");
		opcoes[3].setString("Nomes: " + pJog->getNome(1) + " e " + pJog->getNome(2));
	}
	else
	{
		opcoes[2].setString("Jogadores: 1");
		opcoes[3].setString("Nome: " + pJog->getNome(1));
	}
	for (int i = 2; i <= 3; i++) // obrigatorio por causa de erro de redefinição
	{
		sf::FloatRect bordas = opcoes[i].getLocalBounds();
		opcoes[i].setPosition((Constantes::LARGURA_J - bordas.width) / 2, opcoes[i].getPosition().y);
	}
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
	if (estado == 8)
	{
		pJog->mudarEstado(0);
		return; // obrigatorio para que o menu de ranking não tente usar os comandos dos outros menus
	}

	else if (estado == 7)
	{
		if (nomeDigitado.empty())
			nomeDigitado = (jogadorNome == 1) ? "Jogador1" : "Jogador2"; // nomes padrao
		pJog->setNome(jogadorNome, nomeDigitado);

		if (jogadorNome == 1 && pJog->getNumJogadores() == 2)
			configurarNome(2);
		else
			pJog->mudarEstado(0);
		return;  // obrigatorio para que o menu de nomes não tente usar os comandos dos outros menus
	}

	else if (estado == 6)
	{
		if (opcaoSelec == 0)
			pJog->carregarJogo();
		else if (opcaoSelec == 1)
		{
			if (pJog->salvarJogo(true) && textos.size() < 2)
			{
				sf::Text txtSalvo = montarTexto("Jogo salvo!", 36, 240);
				txtSalvo.setFillColor(sf::Color::Green);
				textos.push_back(txtSalvo);
			}
		}
		else
			pJog->mudarEstado(0);
		return; // obrigatorio para que o menu de pausa não tente usar os comandos dos outros menus
	}

	else if (estado == 4)
	{
		if (opcaoSelec == 0)
			pJog->mudarEstado(0);
		else
			pJog->proxFase();
		return; // obrigatório para que o menu de fim não tente usar os comandos do menu base
	}
	else
	{
		if (opcaoSelec == 0) //fase 1
		{
			pJog->mudarEstado(1);
		}
		else if (opcaoSelec == 1) //fase 2
		{
			pJog->mudarEstado(2);
		}
		else if (opcaoSelec == 2) //altera num jogadores
		{
			if (pJog->getNumJogadores() == 1)
				pJog->setNumJogadores(2);
			else
				pJog->setNumJogadores(1);
			atualizarTextoJogadores();
		}
		else if (opcaoSelec == 3)//menu de nomes
			pJog->mudarEstado(7);
		else if (opcaoSelec == 4)//continuar jogo
		{
			if (temSave)
				pJog->carregarJogo();
		}
		else if (opcaoSelec == 5)//menu de ranking;
			pJog->mudarEstado(8);
		else if (opcaoSelec == 6)//sair
			pJog->mudarEstado(3);
	}

}



void Menu::executar()
{
	bool cima = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
	bool baixo = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
	bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter);
	if (estado == 7)
	{
		cima = baixo = false;
		lerNome();
	}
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
		else if (estado == 0 && i == 4 && !temSave)
			opcoes[i].setFillColor(sf::Color(120, 120, 120));
		else
			opcoes[i].setFillColor(sf::Color::White);

		janela->draw(opcoes[i]);
	}


}
