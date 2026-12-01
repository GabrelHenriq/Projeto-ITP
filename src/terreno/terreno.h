#pragma once
#include <string>

class Terreno {

private:

  int d;
  int largura;
  int profundidade;
  float rugosidade;
  int** altitudes;
  int e1;
  int e2;
  int e3;
  int e4;

public:

  Terreno(int n);

  Terreno();

  ~Terreno();

  void diamond_square(); // mover para private depois

  int obterAltitudePorCoord(int i, int j) const;

  int obterLargura() const;

  int obterProfundidade() const;

  bool salvarMatriz(const std::string& nomeArquivo);

  bool lerMatriz(const std::string& nomeArquivo);

};
