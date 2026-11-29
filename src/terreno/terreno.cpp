#include "terreno.h"
#include <string>
#include <fstream>
#include <cmath>

using namespace std;

Terreno::Terreno(int n){
    if (n == 0){
        d = pow(2, n);
        this->largura = 1;
        this->profundidade = 1;
    } 
    else {
        d = pow(2, n);
        this->largura = (pow(2, n) + 1);
        this->profundidade = (pow(2, n) + 1);
    }
    this->altitudes = new int*[this->largura];
    for (int i = 0; i < this->largura; i++){
        this->altitudes[i] = new int[this->profundidade];
    }
    for (int i = 0; i < this->largura; i++){
        for (int j = 0; j < this->profundidade; j++){
            this->altitudes[i][j] = 0;
        }
    }
}

Terreno::Terreno(){
    d = 0;
    this->largura = 0;
    this->profundidade = 0;
    this->altitudes = nullptr;
}

Terreno::~Terreno(){
    delete[] altitudes;
}

/* 
pega as quatro extremidades;
for(int i = 0; i <= n; i++){
    diamond();
    square();
}

*/

// laço com a dimensao do probelma, gerar diamond, gerar square, dimensao/2, diamond, square, dimensao/4

// laço 
/* int d;
while (d > 1) {
    se d for menor que a largura/altura da matriz, 
    diamond
        calcular d/2 para altura, d/2 para largura, criar o ponto em [i][j] e ir criando pontos [i+d][j] ate ser maior que o numero de colunas e depois
        [i][j+d] ate ser maior que o tamanho de linhas
    square
        dois laços diferentes, coluna começando em d/2, e os pontos calculados sendo d/2 + d
    d = d/2
}
*/

int i = 0;
int j = 0;
int i_aux = 0;
int j_aux = 0;

while(d > 1){
    i = d/2;
    j = d/2;
    // diamond
    while(i < this->largura or j < this->profundidade){
        altitudes[i][j] = 1;
        i_aux = i;
        j_aux = j;
        while (i_aux+d < this->largura){
            i_aux = i_aux + d;
            if (altitudes[i_aux][j] = 0){
                altitudes[i_aux][j] = 1; //mudar para ser o valor da altitude
            }
        }
        while (j_aux+d < this->profundidade){
            j_aux = j_aux + d;
            if (altitudes[i][j_aux] = 0){
                altitudes[i][j_aux] = 1; //mudar para ser o valor da altitude
            }
        }
        i = i + d;
        j = j + d;
    }
    // square
    i = d/2;
    while (i < this->largura){
        j = 0;
        while (j < this->profundidade){
            altitudes[i][j] = 1; //mudar
            j = j + d;
        }
        i = i + d;
    }
    
    j = d/2;
    while(j < this->profundidade){
        i = 0;
        while (i < this->largura){
            altitudes[i][j] = 1; //mudar
            i = i + d;
        }
        j = j + d;
    }
    
    d = d/2;
}

void diamond(){
    int d = 0;

    e1 = 0,0;
    e2 = 0,this->profundidade;
    e3 = this->largura,0;
    e4 = this->largura, this->profundidade;

    ponto novo = (this->largura/2),(this->profundidade/2)

    d++;
}

void square(){

}

int Terreno::obterAltitudePorCoord(int i, int j) const{
    return altitudes[i][j];
}

int Terreno::obterLargura() const {
    return this->largura;
}

int Terreno::obterProfundidade() const {
    return this->profundidade;
}

bool Terreno::salvarMatriz(const string& nomeArquivo){
    ofstream outputFile;
    outputFile.open(nomeArquivo);
    outputFile << this->largura << ' ' << this->profundidade << endl;
    for (int i = 0; i < this->largura; i++){
        for (int j = 0; j < this->profundidade; j++){
            outputFile << altitudes[i][j] << ' ';
        }
        outputFile << endl;
    }
    outputFile.close();
    return true;
}

bool Terreno::lerMatriz(const string& nomeArquivo){
    ifstream inputFile(nomeArquivo);

    inputFile >> this->largura >> this->profundidade;

    delete[] altitudes;

    this->altitudes = new int*[this->largura];
    for (int i = 0; i < this->largura; i++){
        this->altitudes[i] = new int[this->profundidade];
    }

    int novaAltitude;

    for (int i = 0; i < this->largura; i++){
        for (int j = 0; j < this->profundidade; j++){
            inputFile >> novaAltitude;
            this->altitudes[i][j] = novaAltitude;
        }
    }

    return true;
}

