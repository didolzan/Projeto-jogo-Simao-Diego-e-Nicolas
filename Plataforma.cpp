#include "Plataforma.h"

namespace Entidades
{
	namespace Obstaculos
	{
		const float Plataforma::altura = 30.0f;
		const float Plataforma::comprimento = 280.0f;

		Plataforma::Plataforma(bool atv, bool sol, float flut, float fase, float freq) :
			Obstaculo(atv, sol),
			flutuacao( flut > 0.f ? flut : ((rand() % 20) + 25) / 1.f),
			freqAngular(freq > 0.f ? freq : ((rand() % 25) + 30) / 1000.f), //Gerencia a frequencia de oscilacao da plataforma (quanto maior esse numero, menor o periodo)
			faseOscilacao(fase >= 0.f ? fase : ((rand() % 158) + 157) / 100.f) //Aleatoriza a fase em que a oscilacao começa, estando entre o intervalo pi/2 e pi
		{
			carregarTextura(3);
			corpo.setSize(sf::Vector2f(comprimento, altura));
			velocidade.y = 0.f;

			
			const sf::Texture* pTex = sprite.getTexture();
			if (pTex && pTex->getSize().x > 0 && pTex->getSize().y > 0)
			{
				float comprimentoSprite = comprimento / static_cast<float>(pTex->getSize().x);
				float alturaSprite = altura / static_cast<float>(pTex->getSize().y);
				sprite.setScale(comprimentoSprite, alturaSprite);
			}
		}

		Plataforma::~Plataforma()
		{
		}
		void Plataforma::executar()
		{
			aplicarGravidade();
			resistirGravidade();

			if (flutuacao > 0.f)
			{
				faseOscilacao += freqAngular;

				// Derivada da posicao y(t) = y0 + A*sin(w*t) -> vy(t) = A*w*cos(w*t)
				velocidade.y = flutuacao * freqAngular * cos(faseOscilacao);
				y += velocidade.y;
			}

			sprite.setPosition(x, y);
			corpo.setPosition(x, y);
		}
		void Plataforma::salvarDataBuffer()
		{
			Obstaculo::salvarDataBuffer(); 
			buffer << flutuacao << ' ' << faseOscilacao << ' ' << freqAngular << ' ';
		}
		void Plataforma::salvar()
		{
			salvarDataBuffer();  
			ofstream arquivo("Saves/Plataforma.txt", ios::app); 
			arquivo << buffer.str() << endl;
		}
		void Plataforma::obstaculizar(Jogador* pJ)
		{
			if (pJ)
			{
				float velYJog = pJ->getVelocidades().y;
				sf::Vector2f tamJog = pJ->getCorpo().getSize();
				float baseJog = pJ->getY() + tamJog.y;

				if (velYJog >= 0.f && baseJog <= y + 1.f)
				{
					pJ->setVelocidadeY(0.f);
					pJ->setNoChao(true);
				}
			}
			else
			{
				cout << "pJ nulo em obstaculizar de Plataforma de id: " << getId() << endl;
			}
		}
		const float Plataforma::getFlutuacao()
		{
			return flutuacao;
		}
		const float Plataforma::getComprimento()
		{
			return comprimento;
		}
		const float Plataforma::getAltura()
		{
			return altura;
		}
	}
}