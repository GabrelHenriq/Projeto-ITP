#include "terreno.h"
#include <string>
#include <fstream>
#include <cmath>
#include <cstdlib>

using namespace std;

const int DESL_MAX = 500;
const int ALT_MAX = 100;
const int ALT_MIN = -100;
const double RUGOSIDADE_PADRAO = 0.5;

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

void Terreno::diamond_square(int rugosidade){

    if (this->altitudes == nullptr) {
        return;
    }

    int deslocamento_max = DESL_MAX;
    int deslocamento; // rand();

    int e1 = (rand() / (double)RAND_MAX) * (ALT_MAX - ALT_MIN) + ALT_MIN;
    int e2 = (rand() / (double)RAND_MAX) * (ALT_MAX - ALT_MIN) + ALT_MIN;
    int e3 = (rand() / (double)RAND_MAX) * (ALT_MAX - ALT_MIN) + ALT_MIN;
    int e4 = (rand() / (double)RAND_MAX) * (ALT_MAX - ALT_MIN) + ALT_MIN;

    altitudes[0][0] = e1;
    altitudes[d][0] = e2;
    altitudes[0][d] = e3;
    altitudes[d][d] = e4;

    int i = d/2;
    int j = d/2;

    // deslocamento_max = ((e1 + e2 + e3 + e4) / 4);

    // if (deslocamento > deslocamento_max){
    //     deslocamento = deslocamento_max;
    // }

    while(d > 1){
        // diamond
        while(i < this->largura - 1){
            while(j < this->profundidade - 1 ){  
                e1 = altitudes[i - d/2][j - d/2];
                e2 = altitudes[i + d/2][j - d/2];
                e3 = altitudes[i - d/2][j + d/2];
                e4 = altitudes[i + d/2][j + d/2];
                deslocamento = (2.0 * rand() / RAND_MAX - 1) * deslocamento_max; 

                altitudes[i][j] = ((e1 + e2 + e3 + e4) / 4) + deslocamento;
                j += d;
            }
            j = d/2;
            i += d;
        }
        // square
        int cont_espaços = 0;
        i = d/2;
        while (i < this->largura){
            j = 0;
            while (j < this->profundidade){
                if ((i - d/2) > 0){
                    e1 = altitudes[i - d/2][j];
                    cont_espaços++;
                }
                if ((j + d/2) < this->profundidade){
                    e2 = altitudes[i][j + d/2];
                    cont_espaços++;
                }
                if ((i + d/2) < this->largura){
                    e3 = altitudes[i + d/2][j];
                    cont_espaços++;
                }
                if ((j - d/2) > 0){
                    e4 = altitudes[i][j - d/2];
                    cont_espaços++;
                }
                if (cont_espaços > 0){
                    altitudes[i][j] = ((e1 + e2 + e3 + e4) / cont_espaços);
                }
                j = j + d;
                cont_espaços = 0;
            }
            i = i + d;
        }
        j = d/2;
        while(j < this->profundidade){
            i = 0;
            while (i < this->largura){
                if ((i - d/2) > 0){
                    e1 = altitudes[i - d/2][j];
                    cont_espaços++;
                }
                if ((j + d/2) < this->profundidade){
                    e2 = altitudes[i][j + d/2];
                    cont_espaços++;
                }
                if ((i + d/2) < this->largura){
                    e3 = altitudes[i + d/2][j];
                    cont_espaços++;
                }
                if ((j - d/2) > 0){
                    e4 = altitudes[i][j - d/2];
                    cont_espaços++;
                }
                if (cont_espaços > 0){
                    altitudes[i][j] = ((e1 + e2 + e3 + e4) / cont_espaços);
                }
                i = i + d;
                cont_espaços = 0;
            }
            j = j + d;
        }  
        deslocamento_max *= rugosidade;
        d = d/2;
    }
}

void Terreno::gerarDiamondSquare() {
    diamond_square(RUGOSIDADE_PADRAO);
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

