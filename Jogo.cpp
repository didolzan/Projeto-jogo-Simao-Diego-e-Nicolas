#include "Jogo.h"
#include "Constantes_Tamanho.h"
#include <stdlib.h>
#include <time.h>

static const char* ARQUIVO_JOGO = "Saves/Jogo.txt"; //salva qual fase e quantos players
static const char* ARQUIVO_NOMES = "Saves/Nomes.txt"; //salva nomes dos usuários

Jogo::Jogo() :
	GG(),
	pJog1(NULL),
	pJog2(NULL),
	fase_atual(NULL),
	estado_jogo(0),
	numJogadores(1),
	pMenu(NULL),
	pMenuFim(NULL),
	pMenuPausa(NULL),
	pMenuNome(NULL),
	pMenuRanking(NULL),
	fase_concluida(0),
	id_f(0),
	salvou(false),
	nome1("Jogador1"),
	nome2("Jogador2")
{
	ifstream arquivoNomes(ARQUIVO_NOMES);
	if (arquivoNomes.is_open())
	{
		string n1, n2;
		arquivoNomes >> n1 >> n2;
		if (!n1.empty())
			nome1 = n1;
		if (!n2.empty())
			nome2 = n2;
	}

	srand((unsigned int)time(NULL));
	Ente::setGG(&GG);
	pJog1 = new Jogador();
	pMenu = new Menu(this, 0);
	pMenuFim = new Menu(this, 4);
	pMenuPausa = new Menu(this, 6);
	pMenuNome = new Menu(this, 7);
	pMenuRanking = new Menu(this, 8);
	pMenu->atualizarSave();
}

Jogo::~Jogo()
{
	if (fase_atual)
	{
		delete fase_atual;
		fase_atual = NULL;
	}

	if (pMenu)
	{
		delete pMenu;
		pMenu = NULL;
	}
	if (pMenuFim)
	{
		delete pMenuFim;
		pMenuFim = NULL;
	}
	if (pMenuPausa)
	{
		delete pMenuPausa;
		pMenuPausa = NULL;
	}
	if (pMenuNome)
	{
		delete pMenuNome;
		pMenuNome = NULL;
	}
	if (pMenuRanking)
	{
		delete pMenuRanking;
		pMenuRanking = NULL;
	}
	if (pJog1)
	{
		delete pJog1;
		pJog1 = NULL;
	}
	if (pJog2)
	{
		delete pJog2;
		pJog2 = NULL;
	}
}


void Jogo::zerarPontos()
{
	if (pJog1)
		pJog1->zerarPontos();
	if (pJog2)
		pJog2->zerarPontos();

}

void Jogo::restaurarVidas()
{
	if (pJog1)
		pJog1->restaurarVidas();
	if (pJog2)
		pJog2->restaurarVidas();

}

bool Jogo::jogadoresMortos()
{
	if (pJog1->getNumVidas() > 0)
		return false;
	if (pJog2 && pJog2->getNumVidas() > 0)
		return false;
	return true;

}

void Jogo::executar()
{
	while (GG.janelaAberta() && estado_jogo != 3)
	{
		sf::Event evento;

		while (GG.getJanela()->pollEvent(evento))
		{
			if (evento.type == sf::Event::Closed)
			{
				if (estado_jogo == 1 || estado_jogo == 2) // se fechar durante o jogo, também salva
					salvarJogo(false);

				GG.getJanela()->close();
			}
			else if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Escape)
			{
				if (estado_jogo == 1 || estado_jogo == 2)
					mudarEstado(6);
				else if (estado_jogo == 6)
					carregarJogo();
				else if (estado_jogo)
					mudarEstado(0);
			}
		}

		GG.limparJanela();
		if (estado_jogo == 0)
			pMenu->executar();
		else if (estado_jogo == 4 || estado_jogo == 5)
			pMenuFim->executar();
		else if (estado_jogo == 6)
			pMenuPausa->executar();
		else if (estado_jogo == 7)
			pMenuNome->executar();
		else if (estado_jogo == 8)
			pMenuRanking->executar();
		else if (fase_atual)
		{
			fase_atual->executar();
			if (fase_atual->getTerminou())
				mudarEstado(4);
			else if (jogadoresMortos())
				mudarEstado(5);
		}
			
		
		GG.mostrarFrame();
	}
}

void Jogo::criarFase(int id_fase, bool carregar)
{
	if (fase_atual)
	{
		delete fase_atual;
		fase_atual = NULL;
	}
	pJog1->setPosicao(200, Constantes::PISO - 80);
	pJog1->setNome(nome1);
	
	if (numJogadores == 2)
	{
		if (!pJog2)
		{
			pJog2 = new Jogador();
			pJog2->setTeclas(sf::Keyboard::Left, sf::Keyboard::Right, sf::Keyboard::Up, sf::Keyboard::RControl);
		}
		pJog2->setPosicao(80, Constantes::PISO - 80);
		pJog2->setNome(nome2);

	}

	else if (pJog2)
	{
		delete pJog2;
		pJog2 = NULL;
	}

	if (id_fase == 1)

		fase_atual = new Cidade_Abandonada(pJog1, pJog2, !carregar); 

	else if (id_fase == 2)
	 
		fase_atual = new Masmorra(pJog1, pJog2, !carregar);
	
	else 
		cout << "Erro: id de fase" << id_fase << "nao existe em Jogo::criarFase" << endl;

	if (fase_atual)
	{
		id_f = id_fase;
		if (carregar)
			fase_atual->carregar();
	}

}

void Jogo::mudarEstado(int novo_estado)
{
	if ((novo_estado == 7 || novo_estado == 8) && estado_jogo != 0) // nome e ranking só apartir do menu inicial
		return;
	if ((novo_estado == 4 || novo_estado == 5 || novo_estado == 6) && estado_jogo != 1 && estado_jogo != 2)
		return;

	if (novo_estado == 0)
	{
		if (estado_jogo == 6 && !salvou)
			apagarSave();

		delete fase_atual;
		fase_atual = NULL;
		zerarPontos();
		restaurarVidas();
		pMenu->atualizarSave();
	}
	else if (novo_estado == 1)
	{
		apagarSave();
		salvou = false;
		criarFase(1);
	}
	else if (novo_estado == 2)
	{
		apagarSave();
		salvou = false;
		criarFase(2);
	}
	else if (novo_estado == 3)
		GG.getJanela()->close();
	else if (novo_estado == 4)
	{
		fase_concluida = estado_jogo;
		if(fase_concluida == 2) // so guarda pontos ao terminar a fase 2
		{
			if (numJogadores == 2 && pJog2)
				pMenuRanking->adicionarRanking(nome1 + " & " + nome2, pJog1->getPontos() + pJog2->getPontos());
			else
				pMenuRanking->adicionarRanking(nome1, pJog1->getPontos());
		}
		apagarSave(); //apaga save quando ganha
		delete fase_atual;
		fase_atual = NULL;
		restaurarVidas(); 
	
		if (numJogadores == 2 && pJog2)
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), pJog2->getPontos());
		else
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), -1);
	}
	else if (novo_estado == 5)
	{
		fase_concluida = 0;
		apagarSave(); //apaga save quando perde
		delete fase_atual;
		fase_atual = NULL;
		restaurarVidas();

		if (numJogadores == 2 && pJog2)
			pMenuFim->configurarFimDaFase(fase_concluida, fase_concluida < 2, pJog1->getPontos(), pJog2->getPontos());
		else
			pMenuFim->configurarFimDaFase(fase_concluida, 0, pJog1->getPontos(), -1);
	}

	else if (novo_estado == 6)
	{
		salvarJogo(false);
		pMenuPausa->configurarPausa();
	}
	else if (novo_estado == 7)
		pMenuNome->configurarNome(1);

	else if (novo_estado == 8)
		pMenuRanking->configurarRanking();

	estado_jogo = novo_estado;
		
	if ((estado_jogo == 1 || estado_jogo == 2) && fase_atual == NULL)
		estado_jogo = 0;

}

void Jogo::proxFase()
{
	salvou = false;
	mudarEstado(fase_concluida + 1);
}

void Jogo::setNumJogadores(int num)
{
	if (num == 1 || num == 2)
		numJogadores = num;
}

void Jogo::setNome(int jogador, const string& nome)
{
	if (jogador == 1)
		nome1 = nome;
	else if (jogador == 2)
		nome2 = nome;
	ofstream arquivo(ARQUIVO_NOMES, ios::trunc);
	arquivo << nome1 << ' ' << nome2 << endl;
}

const string& Jogo::getNome(int jogador) const
{
	if (jogador == 2)
		return nome2;
	else
		return nome1;
}

const int Jogo::getNumJogadores() const
{
	return numJogadores;
}

void Jogo::apagarSave()
{
	remove(ARQUIVO_JOGO);
}

bool Jogo::salvarJogo(bool salvouM)
{
	if (!fase_atual || (estado_jogo != 1 && estado_jogo != 2 && estado_jogo != 6))
		return false;

	ofstream arquivo(ARQUIVO_JOGO, ios::trunc);
	if (!arquivo.is_open())
		return false;

	arquivo << id_f << ' ' << numJogadores << ' ' << nome1 << ' ' << nome2 << endl;
	arquivo.close();

	fase_atual->salvar();
	if (salvouM)
		salvou = true;
	return true;
}


bool Jogo::carregarJogo()
{
	ifstream arquivo(ARQUIVO_JOGO);
	if (!arquivo.is_open())
		return false;

	int idFase = 0;
	int num = 0;

	arquivo >> idFase >> num;

	if (idFase != 1 && idFase != 2)
		return false;
	string n1, n2;
	arquivo >> n1 >> n2; 
	if (!n1.empty())
		nome1 = n1;
	if (!n2.empty())
		nome2 = n2;

	if (estado_jogo == 0)
		salvou = true; //como vem do menu, o jogador teve que salvar

	setNumJogadores(num);
	criarFase(idFase, true);

	if (!fase_atual)
		return false;

	estado_jogo = idFase;
	return true;
}

bool Jogo::existeSave()
{
	ifstream arquivo(ARQUIVO_JOGO);
	return arquivo.is_open();
}

