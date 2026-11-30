#include "Fase.h"
#include <cstddef>

namespace Fases
{
	static const char* arquivosSave[8] = { "Saves/Jogador.txt", "Saves/Plataforma.txt", "Saves/Teia.txt", "Saves/Espinho.txt", "Saves/Caveira.txt", "Saves/Lobo.txt", "Saves/Mago.txt", "Saves/Magia.txt" };

	Fase::Fase() :
		lista_ents(), Ente(), GC(), pJog1(NULL), pJog2(NULL), maxCaveiras(5), maxPlataformas(7), terminou(0)
	{
		plataformas.clear();
		criarCenario();
	}
		Fase::Fase(Jogador* jogador, Jogador* jogador2) :
		lista_ents(), Ente(), GC(), pJog1(jogador), pJog2(jogador2), maxCaveiras(5), maxPlataformas(7), terminou(0)
	{
		plataformas.clear();
		criarCenario();
		lista_ents.incluir(jogador);
		GC.incluirJogador(jogador);
		if (jogador2)
		{
			lista_ents.incluir(jogador2);
			GC.incluirJogador(jogador2);
		}
	}

	Fase::~Fase()
	{
		plataformas.clear();
		pJog1 = NULL;
		pJog2 = NULL;
	}

	void Fase::executar()
	{
		desenharCenario();
		lista_ents.percorrerExecutar();
		GC.executar();
		lista_ents.percorrerDesenhar();
		verificarFim();
	}

	void Fase::incluirProjetil(Magia* pMag)
	{
		if (pMag)
		{
			lista_ents.incluir(pMag);
			GC.incluirProjetil(pMag);
		}
	}
	void Fase::salvar()
	{
		for (int i = 0; i < 8; i++)
			ofstream arquivo(arquivosSave[i], ios::trunc); //limpa

		lista_ents.percorrerSalvar();
	}
	void Fase::carregar()
	{
		vector<Teia*> teias; // necessário para criar estes obstáculos em cima das plataformas
		vector<Espinho*> espinhos; // necessário para criar estes obstáculos em cima das plataformas
		int numJog = 0;

		for (int i = 0; i < 8; i++)
		{
			ifstream arquivo(arquivosSave[i]);

			if (!arquivo.is_open()) continue;

			string linha;

			while (getline(arquivo, linha))
			{
				if (linha.empty()) continue;

				istringstream ss(linha);

				float x, y, velX, velY;
				bool ativo;

				switch (i)
				{
				case 0: // Jogador
				{
					int num_vidas, pontos, poder, cooldownAtaque, tempoKnockback;
					ss >> x >> y >> ativo >> velX >> velY >> num_vidas >> pontos >> poder >> cooldownAtaque >> tempoKnockback;
					Jogador* pAlvo = (numJog == 0) ? pJog1 : pJog2; // a 1a linha e do jogador 1, a 2a do jogador 2
					numJog++;
					if (pAlvo)
					{
						pAlvo->setPosicao(x, y);
						pAlvo->setAtivo(ativo);
						pAlvo->setVelocidadeX(velX);
						pAlvo->setVelocidadeY(velY);
						pAlvo->setNumVidas(num_vidas);
						pAlvo->setPoder(poder);
						pAlvo->zerarPontos();
						pAlvo->operator+=(pontos);
					}
					break;
				}
				case 1: // Plataforma  
				{
					bool danoso, solido;
					float flutuacao, faseOscilacao, freqAngular;
					ss >> x >> y >> ativo >> velX >> velY >> danoso >> solido >> flutuacao >> faseOscilacao >> freqAngular;;
					Plataforma* pPlat = new Plataforma(ativo, solido, flutuacao, faseOscilacao, freqAngular);
					pPlat->setDanoso(danoso);
					pPlat->setPosicao(x, y);
					pPlat->setVelocidadeX(velX);
					pPlat->setVelocidadeY(velY);
					lista_ents.incluir(pPlat);
					GC.incluirObstaculo(pPlat);
					plataformas.push_back(pPlat);
					break;
				}
				case 2: // Teia
				{
					bool danoso, solido;
					float fatorHorizontal, fatorVertical;
					ss >> x >> y >> ativo >> velX >> velY >> danoso >> solido >> fatorHorizontal >> fatorVertical;
					Teia* pTeia = new Teia(ativo, solido, fatorHorizontal, fatorVertical);
					pTeia->setDanoso(danoso);
					pTeia->setPosicao(x, y);
					pTeia->setVelocidadeX(velX);
					pTeia->setVelocidadeY(velY);
					lista_ents.incluir(pTeia);
					GC.incluirObstaculo(pTeia);
					teias.push_back(pTeia);
					break;
				}
				case 3: // Espinho
				{
					bool danoso, solido;
					int danosidade;
					ss >> x >> y >> ativo >> velX >> velY >> danoso >> solido >> danosidade;
					Espinho* pEsp = new Espinho(ativo, solido, danosidade);
					pEsp->setDanoso(danoso);
					pEsp->setPosicao(x, y);
					pEsp->setVelocidadeX(velX);
					pEsp->setVelocidadeY(velY);
					lista_ents.incluir(pEsp);
					GC.incluirObstaculo(pEsp);
					espinhos.push_back(pEsp);
					break;
				}
				case 4: // Caveira
				{
					int num_vidas, maldade, valor;
					float distPatrulha, distPercorrida;
					ss >> x >> y >> ativo >> velX >> velY >> num_vidas >> maldade >> valor >> distPatrulha >> distPercorrida;
					Caveira* pCaveira = new Caveira(ativo, num_vidas, maldade, valor);
					pCaveira->setPosicao(x, y);
					pCaveira->setDistPatrulha(distPatrulha, distPercorrida);
					pCaveira->setVelocidadeX(velX);
					pCaveira->setVelocidadeY(velY);
					lista_ents.incluir(pCaveira);
					GC.incluirInimigo(pCaveira);
					break;
				}
				case 5: // Lobo
				{
					int num_vidas, maldade, valor, cooldownInvestida;
					float tamanho;
					bool emInvestida;
					ss >> x >> y >> ativo >> velX >> velY >> num_vidas >> maldade >> valor >> tamanho >> cooldownInvestida >> emInvestida;
					Lobo* pLobo = new Lobo(ativo, num_vidas, maldade, valor, tamanho);
					pLobo->setPosicao(x, y);
					pLobo->setVelocidadeX(velX);
					pLobo->setVelocidadeY(velY);
					pLobo->setJogador1(pJog1);
					pLobo->setJogador2(pJog2);
					lista_ents.incluir(pLobo);
					GC.incluirInimigo(pLobo);
					break;
				}
				case 6: // Mago
				{
					int num_vidas, maldade, valor, cooldownMagia;
					short int forca;
					float distanciaIdeal;
					ss >> x >> y >> ativo >> velX >> velY >> num_vidas >> maldade >> valor >> forca >> cooldownMagia >> distanciaIdeal;
					Mago* pMago = new Mago(ativo, num_vidas, maldade, valor, distanciaIdeal);
					pMago->setPosicao(x, y);
					pMago->setVelocidadeX(velX);
					pMago->setVelocidadeY(velY);
					pMago->setForca(forca);
					pMago->setJogador1(pJog1);
					pMago->setJogador2(pJog2);
					pMago->setFase(this);
					lista_ents.incluir(pMago);
					GC.incluirInimigo(pMago);
					break;
				}
				case 7: // Magia
				{
					int dano;
					ss >> x >> y >> ativo >> velX >> velY >> dano;
					Magia* pMagia = new Magia(ativo);
					pMagia->setPosicao(x, y);
					pMagia->setVelocidadeX(velX);
					pMagia->setVelocidadeY(velY);
					pMagia->setDano(dano);
					incluirProjetil(pMagia);
					break;
				}
				}
			}
		}

		// teias e espinhos nas plataformas novamente
		for (int p = 0; p < (int)plataformas.size(); p++)
		{
			Plataforma* pPlat = plataformas[p];
			for (int t = 0; t < (int)teias.size(); t++)
			{
				float base = teias[t]->getY() + teias[t]->getLado();
				if (fabs(base - pPlat->getY()) < 1.f && teias[t]->getX() + teias[t]->getLado() > pPlat->getX() && teias[t]->getX() < pPlat->getX() + pPlat->getComprimento())
					teias[t]->setPlataforma(pPlat);
			}
			for (int e = 0; e < (int)espinhos.size(); e++)
			{
				float base = espinhos[e]->getY() + espinhos[e]->getCorpo().getSize().y;
				if (fabs(base - pPlat->getY()) < 1.f && espinhos[e]->getX() + espinhos[e]->getCorpo().getSize().x > pPlat->getX() && espinhos[e]->getX() < pPlat->getX() + pPlat->getComprimento())
					espinhos[e]->setPlataforma(pPlat);
			}
		}
	}

	const int Fase::getMaxCaveiras() const
	{
		return maxCaveiras;
	}

	const int Fase::getMaxPlataformas() const
	{
		return maxPlataformas;
	}

	const bool Fase::getTerminou() const
	{
		return terminou;
	}

	void Fase::verificarFim()
	{
		const float FRACAO_MEIO = 0.2f; //fator de tolerancia
		Jogador* jogs[2] = { pJog1, pJog2 };

		float centroPortaX = porta.getPosition().x + porta.getSize().x / 2.f;
		float margemX = porta.getSize().x * FRACAO_MEIO;
		float topoPorta = porta.getPosition().y;
		float basePorta = porta.getPosition().y + porta.getSize().y;

		for (int i = 0; i < 2; i++)
		{
			if (jogs[i] && jogs[i]->getNumVidas() > 0)
			{
				sf::Vector2f tamJog = jogs[i]->getCorpo().getSize();
				float centroJogX = jogs[i]->getX() + tamJog.x / 2;
				float centroJogY = jogs[i]->getY() + tamJog.y / 2;

				if (centroJogX >= centroPortaX - margemX && centroJogX <= centroPortaX + margemX && centroJogY >= topoPorta && centroJogY <= basePorta) // se estiver no meio da porta * fator de tolerancia, fase acaba
					terminou = true;
			}
		}
	}

	void Fase::criarCaveiras()
	{
		const int MIN_CAVEIRAS = 3;
		const int QTD_POS = 5;
		int NUM_CAVEIRAS = MIN_CAVEIRAS + rand() % (maxCaveiras - MIN_CAVEIRAS + 1);
		float posX[QTD_POS] = { 400.f, 640.f, 880.f, 1120.f, 1360.f };

		vector<Plataforma*> platsLivres = plataformas;

		// Embaralha a ordem do vetor para variar as posições sorteadas no chão
		for (int i = QTD_POS - 1; i > 0; i--)
		{
			int j = rand() % (i + 1);
			float temp = posX[i];
			posX[i] = posX[j];
			posX[j] = temp;
		}
	
		for ( int i = 0; i < NUM_CAVEIRAS; i++)
		{	
			Caveira* pCaveira = new Caveira();
			sf::Vector2f tamCaveira = pCaveira->getCorpo().getSize();

			if (!platsLivres.empty() && rand() % 2 == 0)
			{
				int indice = rand() % platsLivres.size();
				Plataforma* pPlat = platsLivres[indice];
				platsLivres.erase(platsLivres.begin() + indice);

				pCaveira->setPosicao(pPlat->getX() - (tamCaveira.x / 2.f), pPlat->getY() - tamCaveira.y); //Garante que a caveira spawne na esquerda da plataforma
				pCaveira->setDistPatrulha(pPlat->getComprimento()); //Caveiras que spawnam em plataforma percorrem ela por inteiro.
			}
			else
				pCaveira->setPosicao(posX[i], PISO - tamCaveira.y);

			GC.incluirInimigo(pCaveira);
			lista_ents.incluir(pCaveira);
		}
	}

	void Fase::criarPlataformas()
	{
		const float ALTURA_DEGRAU = 200.f;
		const int MIN_NIVEL1 = 3;
		const int MAX_NIVEL1 = 4;
		const int MAX_NIVEL2 = 3;
		const int MAX_NIVEL3 = 2;

		// Nível 1: garante 3 plataformas
		float posNivel1[MAX_NIVEL1] = { 154.f, 608.f, 1062.f, 1516.f };
		const float Y_NIVEL1 = PISO - ALTURA_DEGRAU;

		for (int i = MAX_NIVEL1 - 1; i > 0; i--)
		{
			//embaralha a ordem do vetor, garantindo que caso apenas 3 plataformas sejam criadas, a plataforma que não será criada seja aleatória.
			int j = rand() % (i + 1);
			float temp = posNivel1[i];
			posNivel1[i] = posNivel1[j];
			posNivel1[j] = temp;
		}

		int qtdNivel1 = MIN_NIVEL1 + (rand() % 2);
		for (int i = 0; i < qtdNivel1 && static_cast<int>(plataformas.size()) < maxPlataformas; i++)
		{
			Plataforma* pPlat = new Plataforma();
			pPlat->setPosicao(posNivel1[i], Y_NIVEL1);
			lista_ents.incluir(pPlat);
			GC.incluirObstaculo(pPlat);
			plataformas.push_back(pPlat);
		}

		// Nível 2 (meio): sorteia de 0 a 3 plataformas; se nascer alguma, a primeira é sempre a do meio
		float posNivel2[MAX_NIVEL2] = { 835.f, 381.f, 1289.f };
		const float Y_NIVEL2 = PISO - (ALTURA_DEGRAU * 2.f);
		bool nivel2Criado = false;

		if (rand() % 2)
		{
			//mesma coisa do nivel 1, aleatoriedade entre qual plataforma (entre a da esquerda e da direita) não sera criada caso apenas 2 sejam
			float temp = posNivel2[1];
			posNivel2[1] = posNivel2[2];
			posNivel2[2] = temp;
		}

		int qtdNivel2 = rand() % 4;

		if (qtdNivel2)
			nivel2Criado = true;

		for (int i = 0; i < qtdNivel2 && static_cast<int>(plataformas.size()) < maxPlataformas; i++)
		{
			Plataforma* pPlat = new Plataforma();
			pPlat->setPosicao(posNivel2[i], Y_NIVEL2);
			lista_ents.incluir(pPlat);
			GC.incluirObstaculo(pPlat);
			plataformas.push_back(pPlat);
		}

		// Nível 3 (topo): chance de nascer até 2 plataformas (somente se houver alguma no nível 2)
		if (nivel2Criado)
		{
			const float POS_X_NIVEL3[MAX_NIVEL3] = { 608.f, 1062.f };
			const float Y_NIVEL3 = PISO - (ALTURA_DEGRAU * 3.f);

			for (int i = 0; i < MAX_NIVEL3 && static_cast<int>(plataformas.size()) < maxPlataformas; i++)
			{

				if (rand() % 2)
				{
					Plataforma* pPlat = new Plataforma();
					pPlat->setPosicao(POS_X_NIVEL3[i], Y_NIVEL3);
					lista_ents.incluir(pPlat);
					GC.incluirObstaculo(pPlat);
					plataformas.push_back(pPlat);
				}
			}
		}
	}

	void Fase::criarCenario()
	{
	
		configurarFundo(10);
		

		chao.setSize(sf::Vector2f(LARGURA_J,ALTURA_J - PISO));
		chao.setPosition(0, PISO);
		chao.setFillColor(sf::Color::White);

		if (pGG)
		{
			sf::Texture* pTex = pGG->carregarTextura(2);
			if (pTex)
			{
				pTex->setRepeated(true);
				chao.setTexture(pTex);

			}
		}

		const float LARGURA_PORTA = 80;
		const float ALTURA_PORTA = 80;
		const float MARGEM_PORTA = 20;

		porta.setSize(sf::Vector2f(LARGURA_PORTA, ALTURA_PORTA));
		porta.setPosition(LARGURA_J - MARGEM_PORTA - LARGURA_PORTA, PISO - ALTURA_PORTA);
		porta.setFillColor(sf::Color::White);

		if (pGG)
		{
			sf::Texture* pTex = pGG->carregarTextura(12);
			if (pTex)
				porta.setTexture(pTex);
		}

		GC.setChao(&chao);
	}

	void Fase::configurarFundo(int idTextura)
	{
		if (pGG)
		{
			sf::Texture* pTexFundo = pGG->carregarTextura(idTextura);
			if (pTexFundo)
			{
				fundo.setTexture(*pTexFundo);
				sf::Vector2u tamTex = pTexFundo->getSize();
				if (tamTex.x > 0 && tamTex.y > 0)
				{
					float escalaX = LARGURA_J / static_cast<float>(tamTex.x);
					float escalaY = PISO / static_cast<float>(tamTex.y);
					fundo.setScale(escalaX, escalaY);
				}
				fundo.setPosition(0.f, 0.f);
			}
		}
	}

	void Fase::desenharCenario()
	{
		if (pGG)
		{
			pGG->desenharElemento(fundo);
			pGG->desenharElemento(chao);
			pGG->desenharElemento(porta);
		}
	}
}