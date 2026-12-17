
#pragma once

#include "pretrazivanje.cpp"

using namespace std;

//u pretrazivanju prostora stanja idemo do dubine D
const int D = 6;

int krizic_kruzic(char na_potezu, int * optimalniPotez, int alfa, int beta, int dubina) {
   char pobijedio = pretrazi();
   switch (pobijedio) {
   case 'x':
      return 1;
   case 'o':
      return -1;
   default:
      if (puna_tablica() || dubina > D) return 0;
   }
   int max_djece = -2;
   int min_djece = 2;
   char drugi_igrac = (na_potezu == 'x') ? 'o' : 'x';
   int optimalni_x = -1;
   int optimalni_o = 1;
   int optimalni;
   int temp;
   int gotovo = 0;
   for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
         for (int k = 0; k < N; k++) {
            if (tablica[i][j][k] == '-') {
               tablica[i][j][k] = na_potezu;
               temp = krizic_kruzic(drugi_igrac, & optimalni, alfa, beta, dubina + 1);

               if (na_potezu == 'x') {
                  if (temp > max_djece) {
                     optimalni_x = N * N * i + N * j + k; //za igraca x, optimalni potez
                     max_djece = temp;
                     if(temp == 1){
                     tablica[i][j][k] = '-';
                     * optimalniPotez = optimalni_x;
                     return 1;
                  }
                  }

                  if (temp > alfa) {
                     alfa = temp;
                  }
                  if (alfa >= beta) {
                     tablica[i][j][k] = '-';
                     gotovo = 1;
                     break;
                  }
               }

               if (na_potezu == 'o') {
                  if (temp < min_djece) {
                     optimalni_o = N * N * i + N * j + k; //za igraca o, optimalni potez
                     min_djece = temp;
                     if(temp == -1){
                     tablica[i][j][k] = '-';
                     * optimalniPotez = optimalni_o;
                     return -1;
                  }
                  }
                  if (temp < beta) {
                     beta = temp;
                  }
                  if (alfa >= beta) {
                     tablica[i][j][k] = '-';
                     gotovo = 1;
                     break;
                  }
               }
               tablica[i][j][k] = '-';
            }
         }
         if (gotovo) break;
      }
      if (gotovo) break;
   }

   if (na_potezu == 'x') {
      * optimalniPotez = optimalni_x;
      return max_djece;
   }

   //inace je na potezu bio igrac o
   * optimalniPotez = optimalni_o;
   return min_djece;
}
