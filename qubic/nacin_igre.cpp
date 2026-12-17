
#pragma once

#include "rekurzija.cpp"

using namespace std;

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
         for (int d = D; d >= 2; d--) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic('o', & isprobaj_potez, -3, 3, d);
            if (isprobaj_rez == -1){
              novi_potez = isprobaj_potez;
              break;
            }
         }
         cout << "Ocekujemo pobjedu o." << endl;
      } else if (predvidnje == 0) {
         cout << "Igra se." << endl;
      }

      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'O';
      ispisi_tablicu();
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'o';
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
      if (predvidnje == 1) {
         for (int d = D; d >= 2; d--) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic('x', & isprobaj_potez, -3, 3, d);
            if (isprobaj_rez == 1){
              novi_potez = isprobaj_potez;
              break;
            }
         }
         cout << "Ocekujemo pobjedu x." << endl;
      } else if (predvidnje == -1) {
         for (int d = 2; d <= D; d++) {
            int novi_rez = krizic_kruzic('x', & novi_potez, -3, 3, d);
            if (novi_rez != -1) break;
         }
         cout << "Ocekujemo pobjedu o." << endl;
      } else if (predvidnje == 0) {
         cout << "Igra se." << endl;
      }
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'X';
      ispisi_tablicu();
      tablica[novi_potez / (N * N)][(novi_potez % (N * N)) / N][novi_potez % N] = 'x';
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

void igracVsKomp(){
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
   char IGRAC = (igrac == 'x') ? 'X' : 'O';

   //prvi potez
   if (igrac == 'o') {
      ispisi_tablicu();
      cout << endl << "Izvolite! Prvi ste na potezu." << endl;
      cout << "Unesite naredbu oblika 'a b c' s brojevima raspona 0-" << N - 1 
        << ".(npr '1 1 1')" << endl;

      cin >> i;
      cin >> j;
      cin >> k;

      while (i < 0 || i > (N - 1) || j < 0 || j > (N - 1) || k < 0 || k > (N - 1)) {
         cout << "Molim, neka svi parametri budu unutar raspona 0-" 
          << N - 1 << "." << endl;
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
      //slucaj da komp gubi
      if ((komp == 'x' && predvidnje == -1) || (komp == 'o' && predvidnje == 1)) {
         for (int d = 2; d <= D; d++) {
            int novi_rez = krizic_kruzic(komp, & novi_potez, -3, 3, d);
            if (novi_rez == 0) break;
         }
         //cout<<"Ocekujemo pobjedu "<<igrac<<"."<<endl;
      //slucaj kad komp pobjeduje
      } else if ((komp == 'o' && predvidnje == -1) || (komp == 'x' && predvidnje == 1)) {
         for (int d = D; d >= 2; d--) {
            int isprobaj_potez;
            int isprobaj_rez = krizic_kruzic(komp, & isprobaj_potez, -3, 3, d);
              if (isprobaj_rez != 0){
              novi_potez = isprobaj_potez;
              break;
            }
         }
         //cout<<"Ocekujemo pobjedu "<<komp<<"."<<endl;
      } else if (predvidnje == 0) {
         //cout<<"Igra se."<<endl;
      }

      if (igrac == 'x' && samo_jednom-- == 1) {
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
         cout << "Molim, neka svi parametri budu unutar raspona 0-" 
          << N - 1 << ".(npr '1 1 1')" << endl;
         cin >> i;
         cin >> j;
         cin >> k;
      }

      while (tablica[i][j][k] != '-') {
         cout << "Odabrali ste mjesto na kojem je vec postavljen " 
          << tablica[i][j][k] << "." << endl;
         cout << "Birajte ponovo." << endl;
         cin >> i;
         cin >> j;
         cin >> k;
         while (i < 0 || i > (N - 1) || j < 0 || j > (N - 1) || k < 0 || k > (N - 1)) {
            cout << "Molim, neka svi parametri budu unutar raspona 0-" 
              << N - 1 << "." << endl;
            cin >> i;
            cin >> j;
            cin >> k;
         }
      }

      tablica[i][j][k] = IGRAC;
      ispisi_tablicu();
      tablica[i][j][k] = igrac;

      if (pretrazi() == igrac) {
         pobjedio = igrac;
         break;
      }
      if (puna_tablica()) {
         pobjedio = '-';
         break;
      }
   }
    cout << "Pobjedio je " << pobjedio << "." << endl;
}
