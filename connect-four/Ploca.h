#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

enum Faza {
    pocetak = 0,
    classicMode = 1,
    vsMode = 2,
    kraj = 3
};

enum Igrac{
    crveni = 1,
    zuti = -1,
    slobodno = 0,
};

int BROJ_ZETONA = 21;
Igrac PRVI_IGRAC = crveni;
const int STUPCI = 7;
const int RETCI = 6;

class Ploca {
public:
	Ploca(int a = STUPCI, int b = RETCI);
	~Ploca();
	bool pobjedio(Igrac a);
    int odradi_najbolji(Igrac a);
    int odradi_potez(Igrac a);
	bool pobjeda(Igrac a);
	bool dostupan_potez();
    void updateStupac();
    void updateOptimStupac();
    int getKraj();
    int getStupac();
    int getZadnji(int i);
    Igrac getPotez();
    int getTable(int i, int j);
    void stupacPlus();
    void stupacMinus();
private:
    Igrac igraca_ploca[STUPCI][RETCI];
    Igrac na_potezu;
    int stupac;
    void promjeniIgraca();
    int najbolji_potez(Igrac igrac_na_potezu, int* optimalniPotez, int alfa, int beta, int dubina);
    int broj_stupaca;
    int broj_redaka;
    int zadnji_popunjen[STUPCI];
    int preostalo_zetona;
    int kraj;
};
int Ploca::getZadnji(int i) {
    return zadnji_popunjen[i];
}
void Ploca::stupacMinus() {
    if (--(stupac) == -1) (stupac) += 1;
    return;
}
void Ploca::stupacPlus() {
    if (++(stupac) == STUPCI) (stupac) -= 1;
    return;
}

Igrac Ploca::getPotez() {
    return na_potezu;
}
int Ploca::getStupac() {
    return stupac;
}
int Ploca::getKraj() {
    return kraj;
}
int Ploca::getTable(int i, int j) {
    return igraca_ploca[i][j];
}
Ploca::Ploca(int a, int b) {
    na_potezu = PRVI_IGRAC;
    stupac = 0;
    kraj = 0;
    na_potezu = PRVI_IGRAC;
    preostalo_zetona = 2*BROJ_ZETONA;
    broj_stupaca = a;
    broj_redaka = b;

    for(int i = 0; i < broj_stupaca; ++i){
        for(int j = 0; j < broj_redaka; ++j){
            igraca_ploca[i][j] = slobodno;
        }
    }

    for(int i = 0; i < broj_stupaca; ++i)
        zadnji_popunjen[i] = -1;

}

Ploca::~Ploca() {
}

bool Ploca::dostupan_potez(){
    if(zadnji_popunjen[stupac] + 1 == broj_redaka){
        return false;
    }
    return true;
}

void Ploca::promjeniIgraca() {
    if (na_potezu == crveni) na_potezu = zuti;
    else na_potezu = crveni;
    stupac = 0;
}

void Ploca::updateOptimStupac() {
    int rezultat = odradi_najbolji(na_potezu);
    if (rezultat == -1) {
        kraj = -1;
        return;
    }
    if (rezultat == 1) {
        kraj = 1;
        return;
    }
    promjeniIgraca();
}

void Ploca::updateStupac() {
    int rezultat = odradi_potez(na_potezu);
    if (rezultat == -1) {
        kraj = -1;
        return;
    }
    if (rezultat == 1) {
        kraj = 1;
        return;
    }
    promjeniIgraca();
}


const int D = 10;

int Ploca::najbolji_potez(Igrac igrac_na_potezu, int* optimalniPotez, int alfa, int beta, int dubina) {
    if (pobjeda(crveni)) return 1;
    if (pobjeda(zuti)) return -1;
    if (preostalo_zetona == 0) return 0;
    if (2 * BROJ_ZETONA - preostalo_zetona >= RETCI * STUPCI) return 0;
    if (dubina > D) return 0;
    int max_djece = -2;
    int min_djece = 2;
    Igrac drugi_igrac = (igrac_na_potezu == crveni) ? zuti : crveni;
    int optimalni_x = -1;
    int optimalni_o = 1;
    int optimalni;
    int temp;
    int gotovo = 0;
    for (int i = 0; i < STUPCI; i++) {
        int temp_stupac = stupac;
        stupac = i;
        if ( dostupan_potez()) {
            odradi_potez(igrac_na_potezu);
            temp = najbolji_potez(drugi_igrac, &optimalni, alfa, beta, dubina + 1);

            if (igrac_na_potezu == crveni) {
                if (temp > max_djece) {
                    optimalni_x = i;
                    max_djece = temp;
                    if (temp == 1) {
                        stupac = i;
                        igraca_ploca[stupac][zadnji_popunjen[stupac]] = slobodno;
                        zadnji_popunjen[stupac]--;
                        stupac = temp_stupac;
                        preostalo_zetona++;
                        *optimalniPotez = optimalni_x;
                        return 1;
                    }
                }

                if (temp > alfa) {
                    alfa = temp;
                }
                if (alfa >= beta) {
                    stupac = i;
                    igraca_ploca[stupac][zadnji_popunjen[stupac]] = slobodno;
                    zadnji_popunjen[stupac]--;
                    stupac = temp_stupac;
                    preostalo_zetona++;
                    gotovo = 1;
                    break;
                }
            }

            if (igrac_na_potezu == zuti) {
                if (temp < min_djece) {
                    optimalni_o = i;
                    min_djece = temp;
                    if (temp == -1) {
                        stupac = i;
                        igraca_ploca[stupac][zadnji_popunjen[stupac]] = slobodno;
                        zadnji_popunjen[stupac]--;
                        stupac = temp_stupac;
                        preostalo_zetona++;
                        *optimalniPotez = optimalni_o;
                        return -1;
                    }
                }
                if (temp < beta) {
                    beta = temp;
                }
                if (alfa >= beta) {
                    stupac = i;
                    igraca_ploca[stupac][zadnji_popunjen[stupac]] = slobodno;
                    zadnji_popunjen[stupac]--;
                    stupac = temp_stupac;
                    preostalo_zetona++;
                    gotovo = 1;
                    break;
                }
            }
            stupac = i;
            igraca_ploca[stupac][zadnji_popunjen[stupac]] = slobodno;
            zadnji_popunjen[stupac]--;
            stupac = temp_stupac;
            preostalo_zetona++;
        }
        if (gotovo) break;
    }

    if (igrac_na_potezu == crveni) {
        *optimalniPotez = optimalni_x;
        return max_djece;
    }

    *optimalniPotez = optimalni_o;
    return min_djece;
}

/*
int Ploca::najbolji_potez(Igrac a, int potez, int dubina) {
    if (dubina == 7) return 0;

    int min_djece = 2;
    int max_djece = -2;
    int temp_stupac = stupac;
    stupac = potez;
    int rezultat = odradi_potez(a);
    if (rezultat == -1) {
        return 0;
    }
    else if (rezultat == 1 && a == crveni) {
        return 1;
    }
    else if (rezultat == 1 && a != crveni) {
        return -1;
    }

    int optimalni;
    Igrac b;

    if (a == crveni) {
        b = zuti;
        optimalni = -2;
    }
    else {
        b = crveni;
        optimalni = 2;
    }

    for (int i = 0; i < STUPCI; i++) {
        if (!dostupan_potez()) continue;
        int temp = najbolji_potez(b, i, dubina + 1);
        if (a == crveni) {
            if (temp > max_djece) {
                max_djece = temp;
            }
            optimalni = std::max(optimalni, temp);
        }
        else {
            if (temp < min_djece) {
                min_djece = temp;
            }
            optimalni = std::min(optimalni, temp);
        }
    }

    stupac = temp_stupac;
    igraca_ploca[stupac][zadnji_popunjen[stupac]--] = slobodno;
    preostalo_zetona++;

    return optimalni;
}
*/
int Ploca::odradi_najbolji(Igrac a) {
    /*
    for (int i = 0; i < STUPCI; i++) {
        stupac = i;
        if (dostupan_potez()) return odradi_potez(a);
    }
    int najbolji_index;
    if (a == crveni) najbolji_index = -2;
    else najbolji_index = 2;
    int najbolji_vrijednost = 0;
    */
    /*
    for (int i = 0; i < STUPCI; i++) {
        if (a == crveni && najbolji_vrijednost < temp)
                najbolji_index = i;
        if (a == zuti && najbolji_vrijednost > temp)
                najbolji_index = i;
    }
    for (int i = 0; i < STUPCI; i++) {
        stupac = i;
        if (dostupan_potez()) return odradi_potez(a);
    }
    */
    //-----------------------------
    /**/
    int novi_potez;
    int temp = najbolji_potez(a, &novi_potez, -3, 3, 1);
    stupac = novi_potez;
    return odradi_potez(a);
    
}

int Ploca::odradi_potez(Igrac a)
{
    if(!dostupan_potez()){
        return false;
    }
    igraca_ploca[stupac][++(zadnji_popunjen[stupac])] = a;
    if (--preostalo_zetona == 0) return -1;
    if (2*BROJ_ZETONA - preostalo_zetona >= RETCI * STUPCI) return -1;
    return pobjeda(a);
}

bool Ploca::pobjeda(Igrac a){
    int istih_za_redom;
    int x = stupac;
    int y = zadnji_popunjen[stupac];
    if (y < 0) return false; //stupac je prazan
    //moramo provjerit sva cetri smjera ima li pobjede
    //L-D
    istih_za_redom = 1;
    for(int i = x+1; i < broj_stupaca ; i++){
        if(igraca_ploca[i][y] == a){
            istih_za_redom++;
        }
        else break;
    }
    for(int i = x-1; i >= 0 ; i--){
        if(igraca_ploca[i][y] == a){
            istih_za_redom++;
        }
        else break;
    }
    if(istih_za_redom >= 4) return true;
    //G-D
    istih_za_redom = 1;
    for(int i = y+1; i < broj_redaka ; i++){
        if(igraca_ploca[x][i] == a){
            istih_za_redom++;
        }
        else break;
    }
    for(int i = y-1; i >= 0 ; i--){
        if(igraca_ploca[x][i] == a){
            istih_za_redom++;
        }
        else break;
    }
    if(istih_za_redom >= 4) return true;
    //glavna dijagonala
    istih_za_redom = 1;
    for(int i = 1; x+i < broj_stupaca && y+i < broj_redaka ; i++){
        if(igraca_ploca[x+i][y+i] == a){
            istih_za_redom++;
        }
        else break;
    }
    for (int i = 1; x-i >= 0 && y-i >= 0; i++) {
        if(igraca_ploca[x-i][y-i] == a){
            istih_za_redom++;
        }
        else break;
    }
    if(istih_za_redom >= 4) return true;
    //sporedna dijagonala
    istih_za_redom = 1;
    for(int i = 1; x+i < broj_stupaca && y-i >= 0 ; i++){
        if(igraca_ploca[x+i][y-i] == a){
            istih_za_redom++;
        }
        else break;
    }
    for(int i = 1; x-i >= 0 && y+i < broj_redaka ; i++){
        if(igraca_ploca[x-i][y+i] == a){
            istih_za_redom++;
        }
        else break;
    }
    if(istih_za_redom >= 4) return true;

    return false;
}
