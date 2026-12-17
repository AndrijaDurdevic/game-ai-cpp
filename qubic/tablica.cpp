#pragma once

#include <iostream>

#include <string>

using namespace std;

//programiramo igricu krizic-kruzic u tri dimenzije NxNxN za neki N
const int N = 4;
char tablica[N][N][N];

//poziva se prije početka igre i postavlja vrijednosti svih kućica na '-' 
void inicijaliziraj() {
   for (int i = 0; i < N; i++) {
      for (int k = 0; k < N; k++) {
         for (int j = 0; j < N; j++) {
            tablica[i][j][k] = '-';
         }
      }
   }
}

//vraća 1 ako su sve kućice zauzete, 0 inače
int puna_tablica() {
   for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
         for (int k = 0; k < N; k++) {
            if (tablica[i][j][k] != 'x' && tablica[i][j][k] != 'o') return 0;
         }
      }
   }
   return 1;
}

//ispisuje tablicu koja predstavlja igraču ploču
void ispisi_tablicu() {
   for (int i = 0; i < N; i++) {
      for (int k = 0; k < N; k++) {
         for (int j = 0; j < N; j++) {
            cout << tablica[i][j][k];
            cout << " ";
         }
         cout << "   ";
      }
      cout << endl;
   }
   cout << endl;

}
