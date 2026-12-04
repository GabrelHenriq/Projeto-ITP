#pragma once
#include <string>

class Terreno {

private:

  int d;
  int largura;
  int profundidade;
  int** altitudes;

  void diamond_square(int rugosidade);

public:

  Terreno(int n);

  Terreno();

  ~Terreno();

  void gerarDiamondSquare();

  int obterAltitudePorCoord(int i, int j) const;

  int obterLargura() const;

  int obterProfundidade() const;

  bool salvarMatriz(const std::string& nomeArquivo);

  bool lerMatriz(const std::string& nomeArquivo);

};
