
#pragma once

#include "tablica.cpp"

using namespace std;

//kriteriji pobjede - pomoćne funkcije za pretrazi()
char pretrazi_retke();
char pretrazi_stupce();
char pretrazi_visine();
char pretrazi_m_dijagonale();
char pretrazi_v_dijagonale();

//vraća pobjednika ili '-' u slučaju da pobjednika nema
char pretrazi() {
   switch (pretrazi_retke()) {
   case 'x':
      return 'x';
   case 'o':
      return 'o';
   default:
      break;
   }
   switch (pretrazi_stupce()) {
   case 'x':
      return 'x';
   case 'o':
      return 'o';
   default:
      break;
   }
   switch (pretrazi_visine()) {
   case 'x':
      return 'x';
   case 'o':
      return 'o';
   default:
      break;
   }
   switch (pretrazi_m_dijagonale()) {
   case 'x':
      return 'x';
   case 'o':
      return 'o';
   default:
      break;
   }
   switch (pretrazi_v_dijagonale()) {
   case 'x':
      return 'x';
   case 'o':
      return 'o';
   default:
      break;
   }
   return '-';
}

char pretrazi_retke() {
   for (int k = 0; k < N; k++) {
      for (int j = 0; j < N; j++) {
         int sviIsti = 1;
         for (int i = 1; i < N; i++) {
            if (tablica[i][j][k] == '-') {
               sviIsti = 0;
               break;
            }
            if (tablica[i][j][k] != tablica[i - 1][j][k]) {
               sviIsti = 0;
               break;
            }
         }
         if (sviIsti) return tablica[0][j][k];
      }
   }
   return '-';
}
char pretrazi_stupce() {
   for (int k = 0; k < N; k++) {
      for (int i = 0; i < N; i++) {
         int sviIsti = 1;
         for (int j = 1; j < N; j++) {
            if (tablica[i][j][k] == '-') {
               sviIsti = 0;
               break;
            }
            if (tablica[i][j][k] != tablica[i][j - 1][k]) {
               sviIsti = 0;
               break;
            }
         }
         if (sviIsti) return tablica[i][0][k];
      }
   }
   return '-';
}
char pretrazi_visine() {
   for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
         int sviIsti = 1;
         for (int k = 1; k < N; k++) {
            if (tablica[i][j][k] == '-') {
               sviIsti = 0;
               break;
            }
            if (tablica[i][j][k] != tablica[i][j][k - 1]) {
               sviIsti = 0;
               break;
            }
         }
         if (sviIsti) return tablica[i][j][0];
      }
   }
   return '-';
}
char pretrazi_m_dijagonale() {
   //prvo pretrazi dijagonale uz prvu koordinatu
   for (int i = 0; i < N; i++) {
      int sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[i][k][k] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[i][k][k] != tablica[i][k - 1][k - 1]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[i][0][0];
      sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[i][k][N - 1 - k] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[i][k][N - 1 - k] != tablica[i][k - 1][N - k]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[i][0][N - 1];
   }

   //sad pretrazi uz drugu koordinatu
   for (int i = 0; i < N; i++) {
      int sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[k][i][k] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[k][i][k] != tablica[k - 1][i][k - 1]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[0][i][0];
      sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[k][i][N - 1 - k] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[k][i][N - 1 - k] != tablica[k - 1][i][N - k]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[0][i][N - 1];
   }

   //sad pretrazi uz trecu koordinatu
   for (int i = 0; i < N; i++) {
      int sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[k][k][i] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[k][k][i] != tablica[k - 1][k - 1][i]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[0][0][i];
      sviIsti = 1;
      for (int k = 1; k < N; k++) {
         if (tablica[k][N - 1 - k][i] == '-') {
            sviIsti = 0;
            break;
         }
         if (tablica[k][N - 1 - k][i] != tablica[k - 1][N - k][i]) {
            sviIsti = 0;
            break;
         }
      }
      if (sviIsti) return tablica[0][N - 1][i];
   }

   return '-';
}
char pretrazi_v_dijagonale() {

   int sviIsti = 1;
   for (int k = 1; k < N; k++) {
      if (tablica[k][k][k] == '-') {
         sviIsti = 0;
         break;
      }
      if (tablica[k][k][k] != tablica[k - 1][k - 1][k - 1]) {
         sviIsti = 0;
         break;
      }
   }
   if (sviIsti) return tablica[0][0][0];

   sviIsti = 1;
   for (int k = 1; k < N; k++) {
      if (tablica[k][k][N - 1 - k] == '-') {
         sviIsti = 0;
         break;
      }
      if (tablica[k][k][N - 1 - k] != tablica[k - 1][k - 1][N - k]) {
         sviIsti = 0;
         break;
      }
   }
   if (sviIsti) return tablica[0][0][N - 1];

   sviIsti = 1;
   for (int k = 1; k < N; k++) {
      if (tablica[k][N - 1 - k][k] == '-') {
         sviIsti = 0;
         break;
      }
      if (tablica[k][N - 1 - k][k] != tablica[k - 1][N - k][k - 1]) {
         sviIsti = 0;
         break;
      }
   }
   if (sviIsti) return tablica[0][N - 1][0];

   sviIsti = 1;
   for (int k = 1; k < N; k++) {
      if (tablica[k][N - 1 - k][N - 1 - k] == '-') {
         sviIsti = 0;
         break;
      }
      if (tablica[k][N - 1 - k][N - 1 - k] != tablica[k - 1][N - k][N - k]) {
         sviIsti = 0;
         break;
      }
   }
   if (sviIsti) return tablica[0][N - 1][N - 1];
   return '-';

}
