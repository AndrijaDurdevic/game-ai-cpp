#include <iostream>

#include <string>


using namespace std;

//programiramo igricu krizic-kruzic u tri dimenzije NxNxN za neki N
const int N = 4;
const int D = 6;
char tablica[N][N][N];
//radimo kompjuter treba u svakom trenutku naci najbolji moguci potez
//while petlja koja se vrti sve dok igra nije gotova
//provjeri je li gotova igra, ako nije trazi najbolji potez i igra ga
//trebaju nam ove funkcije:
//pretrazi: pretrazi_retke, pretrazi_stupce, pretrazi_visine, pretrazi_m_dijagonale, pretrazi_v_dijagonale,
//puna_tablica, pobjednik, sljedeci_potez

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
/*
char pretrazi_debug(){
    cout<<"pretrazi_retke";
    switch(pretrazi_retke()){
        case 'x': return 'x';
        case 'o': return 'o';
        default: break;
    }
    cout<<", pretrazi_stupce";
    switch(pretrazi_stupce()){
        case 'x': return 'x';
        case 'o': return 'o';
        default: break;
    }
    cout<<", pretrazi_visine";
    switch(pretrazi_visine()){
        case 'x': return 'x';
        case 'o': return 'o';
        default: break;
    }
    cout<<", pretrazi_m_dijagonale";
    switch(pretrazi_m_dijagonale()){
        case 'x': return 'x';
        case 'o': return 'o';
        default: break;
    }
    cout<<", pretrazi_v_dijagonale";
    switch(pretrazi_v_dijagonale()){
        case 'x': return 'x';
        case 'o': return 'o';
        default: break;
    }
    cout<<endl<<"nista nije nadeno"<<endl;
    return '-';
}
*/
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
void inicijaliziraj() {
   for (int i = 0; i < N; i++) {
      for (int k = 0; k < N; k++) {
         for (int j = 0; j < N; j++) {
            tablica[i][j][k] = '-';
         }
      }
   }
}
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

void kompVsKomp() {

   char pobjedio;
   int novi_potez = -1;
   int predvidnje;
   while (1) {
      novi_potez = -1;
      predvidnje = krizic_kruzic('o', & novi_potez, -3, 3, 1);
      if (predvidnje == 1) {
         for (int d = 2; d <= D; d++) {
            int novi_rez = krizic_kruzic('o', & novi_potez, -3, 3, d);
            if (novi_rez != 1) break;
         }
         cout << "Ocekujemo pobjedu x." << endl;
      } else if (predvidnje == -1) {
         for (int d = D; d >= 2; d++) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic('o', & isprobaj_potez, -3, 3, d);
            if (isprobaj_rez != 1) break;
            novi_potez = isprobaj_potez;
         }
         cout << "Ocekujemo pobjedu o." << endl;
      } else if (predvidnje == 0) {
         cout << "Igra se." << endl;
      } else {
         cout << "fja je vratila " << predvidnje << endl;
      }
      cout << novi_potez << endl;
      cout << novi_potez / (N * N) << "  " << (novi_potez % (N * N)) / N << "  " << novi_potez % N << endl;
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'o';
      ispisi_tablicu();
      if (pretrazi() == 'o') {
         pobjedio = 'o';
         break;
      }
      if (puna_tablica()) {
         pobjedio = '-';
         break;
      }

      novi_potez = -1;
      predvidnje = krizic_kruzic('x', & novi_potez, -3, 3, 1);
      cout << predvidnje << endl;
      if (predvidnje == 1) {
         for (int d = D; d >= 2; d++) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic('x', & isprobaj_potez, -3, 3, d);
            if (isprobaj_rez != 1) break;
            novi_potez = isprobaj_potez;
         }
         cout << "Ocekujemo pobjedu x." << endl;
      } else if (predvidnje == -1) {
         for (int d = 2; d <= D; d++) {
            int novi_rez = krizic_kruzic('x', & novi_potez, -3, 3, d);
            if (novi_rez != 1) break;
         }
         cout << "Ocekujemo pobjedu o." << endl;
      } else if (predvidnje == 0) {
         cout << "Igra se." << endl;
      } else {
         cout << "fja je vratila " << predvidnje << endl;
      }
      cout << novi_potez << endl;
      cout << novi_potez / (N * N) << "  " << (novi_potez % (N * N)) / N << "  " << novi_potez % N << endl;
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'x';
      ispisi_tablicu();
      if (pretrazi() == 'x') {
         pobjedio = 'x';
         break;
      }
      if (puna_tablica()) {
         pobjedio = '-';
         break;
      }
   }

   cout << "Pobjedio je " << pobjedio << "." << endl;
}

int main() {

   inicijaliziraj();

   string igrac_s;
   int i;
   int j;
   int k;
   cout << "Zelite li igrati kao krizic('x') ili kao kruzic('o')?" << endl;
   cin >> igrac_s;
   while (igrac_s.length() != 1 || (igrac_s[0] != 'x' && igrac_s[0] != 'o')) {
      cout << "Molim, unesite simbol 'x' ili 'o'!" << endl;
      cin >> igrac_s;
   }
   char igrac = igrac_s[0];
   char komp = (igrac == 'x') ? 'o' : 'x';
   char KOMP = (komp == 'x') ? 'X' : 'O';
   char IGRAC = (igrac == 'x') ? 'X' : 'O';;

   //prvi potez
   if (igrac == 'o') {
      ispisi_tablicu();
      cout << "Izvolite! Prvi ste na potezu." << endl;
      cout << "Unesite naredbu oblika 'a b c' s brojevima raspona 0-" << N - 1 << ".(npr '1 1 1')" << endl;

      cin >> i;
      cin >> j;
      cin >> k;

      while (i < 0 || i > (N - 1) || j < 0 || j > (N - 1) || k < 0 || k > (N - 1)) {
         cout << "Molim, neka svi parametri budu unutar raspona 0-" << N - 1 << "." << endl;
         cin >> i;
         cin >> j;
         cin >> k;
      }
      tablica[i][j][k] = IGRAC;
      ispisi_tablicu();
      tablica[i][j][k] = igrac;
   }

   int samo_jednom = 1;
   char pobjedio;
   int novi_potez = -1;
   int predvidnje;
   while (1) {
      //tu pozovi krizic kruzic
      novi_potez = -1;
      predvidnje = krizic_kruzic(komp, & novi_potez, -3, 3, 1);
      //krvolocna modifikacija
      if ((komp == 'x' && predvidnje == -1) || (komp == 'o' && predvidnje == 1)) {
         for (int d = 2; d <= D; d++) {
            int novi_rez = krizic_kruzic(komp, & novi_potez, -3, 3, d);
            if (novi_rez != 1) break;
         }
         //cout<<"Ocekujemo pobjedu "<<igrac<<"."<<endl;
      } else if ((komp == 'o' && predvidnje == -1) || (komp == 'x' && predvidnje == 1)) {
         for (int d = D; d >= 2; d++) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic(komp, & isprobaj_potez, -3, 3, d);
            if (isprobaj_rez != 1) break;
            novi_potez = isprobaj_potez;
         }
         //cout<<"Ocekujemo pobjedu "<<komp<<"."<<endl;
      } else if (predvidnje == 0) {
         //cout<<"Igra se."<<endl;
      }

      if (igrac == 'x' && samo_jednom--) {
         cout << "Vas protivnik igra prvi potez:" << endl;
      }
      else {
         cout << "Slijedeci potez Vaseg protivnika:" << endl;
      }
      //tu pospremi rezultat & ispisi
      KOMP = (komp == 'x') ? 'X' : 'O';
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = KOMP;
      ispisi_tablicu();
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = komp;

      //provjeri je li kraj igre
      if (pretrazi() == komp) {
         pobjedio = komp;
         break;
      }
      if (puna_tablica()) {
         pobjedio = '-';
         break;
      }

      cout << "Unesite svoj sljedeci potez:" << endl;

      cin >> i;
      cin >> j;
      cin >> k;

      while (i < 0 || i > (N - 1) || j < 0 || j > (N - 1) || k < 0 || k > (N - 1)) {
         cout << "Molim, neka svi parametri budu unutar raspona 0-" << N - 1 << ".(npr '1 1 1')" << endl;
         cin >> i;
         cin >> j;
         cin >> k;
      }

      while (tablica[i][j][k] != '-') {
         cout << "Odabrali ste mjesto na kojem je vec postavljen " << tablica[i][j][k] << "." << endl;
         cout << "Birajte ponovo." << endl;
         cin >> i;
         cin >> j;
         cin >> k;
         while (i < 0 || i > (N - 1) || j < 0 || j > (N - 1) || k < 0 || k > (N - 1)) {
            cout << "Molim, neka svi parametri budu unutar raspona 0-" << N - 1 << "." << endl;
            cin >> i;
            cin >> j;
            cin >> k;
         }
      }

      tablica[i][j][k] = IGRAC;
      ispisi_tablicu();
      tablica[i][j][k] = igrac;

      if (pretrazi() == 'x') {
         pobjedio = 'x';
         break;
      }
      if (puna_tablica()) {
         pobjedio = '-';
         break;
      }
   }
   cout << "Pobjedio je " << pobjedio << "." << endl;

   return 0;
}