#include "terreno.h"
#include <string>
#include <fstream>
#include <cmath>
#include <cstdlib>

using namespace std;

Terreno::Terreno(int n){
    if (n == 0){
        d = 1;
        this->largura = 1;
        this->profundidade = 1;
    } 
    else {
        d = pow(2, n);
        this->largura = d + 1;
        this->profundidade = d + 1;
    }
    this->altitudes = new int*[this->largura];
    for (int i = 0; i < this->largura; i++){
        this->altitudes[i] = new int[this->profundidade];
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

void Terreno::diamond_square(){

    if (this->altitudes == nullptr) {
        return;
    }

    int e1 = rand();
    int e2 = rand();
    int e3 = rand();
    int e4 = rand();

    altitudes[0][0] = e1;
    altitudes[d][0] = e2;
    altitudes[0][d] = e3;
    altitudes[d][d] = e4;

    int i = 0;
    int j = 0;
    int i_aux = 0;
    int j_aux = 0;

    while(d > 1){
//        i = d/2;
  //      j = d/2;
        // diamond
        while(i < this->profundidade - 1){
            while (j < this->largura - 1){
                i_aux = i/2;
                j_aux = j/2;
                e1 = altitudes[i][j];
                e2 = altitudes[i][j + d];
                e3 = altitudes[i + d][j];
                e4 = altitudes[i + d][j + d];
                altitudes[i_aux][j_aux] = ((e1 + e2 + e3 + e4) / 4); //mudar para ser o valor da altitude
                j = j + d;
            }
            i = i + d;
        }
        // while(i < this->largura or j < this->profundidade){
        //     altitudes[i][j] = ((e1 + e2 + e3 + e4) / 4); //mudar para ser o valor da altitude
        //     i_aux = i;
        //     j_aux = j;
        //     while (i_aux+d < this->largura){
        //         i_aux = i_aux + d;
        //         if (altitudes[i_aux][j] = 0){
        //             e1 = altitudes[i_aux - d/2][j - d/2];
        //             e2 = altitudes[i_aux + d/2][j - d/2];
        //             e3 = altitudes[i_aux - d/2][j + d/2];
        //             e4 = altitudes[i_aux + d/2][j + d/2];
        //             altitudes[i_aux][j] = ((e1 + e2 + e3 + e4) / 4);
        //         }
        //     }
        //     while (j_aux+d < this->profundidade){
        //         j_aux = j_aux + d;
        //         if (altitudes[i][j_aux] = 0){
        //             e1 = altitudes[i_aux - d/2][j - d/2];
        //             e2 = altitudes[i_aux + d/2][j - d/2];
        //             e3 = altitudes[i_aux - d/2][j + d/2];
        //             e4 = altitudes[i_aux + d/2][j + d/2];
        //             altitudes[i_aux][j] = ((e1 + e2 + e3 + e4) / 4);
        //         }
        //     }
        //     i = i + d;
        //     j = j + d;
        // }
        // square
/*         i = d/2;
        while (i < this->largura){
            j = 0;
            while (j < this->profundidade){
                e1 = altitudes[i - d/2][j];
                e2 = altitudes[i][j + d/2];
                e3 = altitudes[i + d/2][j];
                e4 = altitudes[i][j - d/2];
                altitudes[i][j] = ((e1 + e2 + e3 + e4) / 4);
                j = j + d;
            }
            i = i + d;
        }
        
        j = d/2;
        while(j < this->profundidade){
            i = 0;
            while (i < this->largura){
                e1 = altitudes[i - d/2][j];
                e2 = altitudes[i][j + d/2];
                e3 = altitudes[i + d/2][j];
                e4 = altitudes[i][j - d/2];
                altitudes[i][j] = ((e1 + e2 + e3 + e4) / 4);
                i = i + d;
            }
            j = j + d;
        }
*/        
        d = d/2;
    }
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

