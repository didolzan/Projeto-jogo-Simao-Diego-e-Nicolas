#include "Gerenciador_Grafico.h"
#include "Ente.h"
#include "Constantes_Tamanho.h"
#include <stdexcept>

namespace Gerenciadores 
{
    Gerenciador_Grafico::Gerenciador_Grafico() :
        janela(new sf::RenderWindow(sf::VideoMode(Constantes::LARGURA_J, Constantes::ALTURA_J), "Reinos e Espadas")),
        mapaTexturas(),
        fonte()
    {
        if (janela)
            janela->setFramerateLimit(60);

        if (!fonte.loadFromFile("C:/Windows/Fonts/arial.ttf"))
        {
            if (janela)
            {
                if (janela->isOpen())
                    janela->close();
                delete janela;
                janela = NULL;
            }
            throw runtime_error(string("Erro ao carregar fonte em Gerenciador_Grafico!"));
        }
    }

    Gerenciador_Grafico::~Gerenciador_Grafico() 
    {
        map<int, sf::Texture*>::iterator it;
        for (it = mapaTexturas.begin(); it != mapaTexturas.end(); ++it)
        {
            if (it->second)
            {
                delete it->second;
                it->second = NULL;
            }
        }

        mapaTexturas.clear();

        if (janela) 
        {
            if (janela->isOpen()) 
                janela->close();
            delete janela;
            janela = NULL;
        }
    }

    void Gerenciador_Grafico::desenharEnte(Ente* pE) 
    {
        if (janela)
            if (pE)
                if (pE->getSprite())
                    janela->draw(*(pE->getSprite()));
                else
					cerr << "Erro: ponteiro para sprite nulo em desenharEnte()" << endl;
            else
				cerr << "Erro: ponteiro para Ente nulo em desenharEnte()" << endl;
        else 
            cerr << "Erro: ponteiro para janela nulo em desenharEnte()" << endl;
    }

    void Gerenciador_Grafico::desenharElemento(const sf::Drawable& elemento)
    {
        if (janela)
            janela->draw(elemento);

        else
            cerr << "Erro: ponteiro para janela nulo em desenharElemento()" << endl;
    }

    sf::Texture* Gerenciador_Grafico::carregarTextura(int caminho) 
    {
        if (mapaTexturas.count(caminho) > 0)
            return mapaTexturas[caminho];
            
        // mapeia os id_tipo para os caminhos dos arquivos de imagem
        string arquivoPath;
        switch (caminho) 
        {
            case 1: arquivoPath = "Assets/player.png"; break;
            case 2: arquivoPath = "Assets/chao.png"; break;
            case 3: arquivoPath = "Assets/plataforma.png"; break;
            case 4: arquivoPath = "Assets/teia.png"; break;
            case 5: arquivoPath = "Assets/espinhos.png"; break;
            case 6: arquivoPath = "Assets/caveira.png"; break;
            case 7: arquivoPath = "Assets/lobo.png"; break;
            case 8: arquivoPath = "Assets/mago.png"; break;
            case 9 : arquivoPath = "Assets/magia.png"; break;
            case 10: arquivoPath = "Assets/Cidade_Abandonada.png"; break;
            case 11: arquivoPath = "Assets/Masmorra.png"; break;
            case 12: arquivoPath = "Assets/porta.png"; break;
            default:
                cerr << "Erro: ID de textura desconhecido: " << caminho << endl;
                return NULL;
        }

        sf::Texture* novaTextura = new sf::Texture();
        if (!novaTextura->loadFromFile(arquivoPath))
        {
            delete novaTextura;
            throw runtime_error("Erro ao carregar textura: " + arquivoPath);
        }

        mapaTexturas[caminho] = novaTextura;
        return novaTextura;
    }

    bool Gerenciador_Grafico::janelaAberta() 
    {
        if (janela) 
            return janela->isOpen();
        return false;
    }

    void Gerenciador_Grafico::limparJanela() 
    {
        if (janela) 
            janela->clear(sf::Color::Black);
    }

    void Gerenciador_Grafico::mostrarFrame() 
    {
        if (janela)
            janela->display();
    }

    sf::RenderWindow* Gerenciador_Grafico::getJanela() 
    {
        return janela;
    }

    sf::Font* Gerenciador_Grafico::getFonte()
    {
        return &fonte;
    }
}


















