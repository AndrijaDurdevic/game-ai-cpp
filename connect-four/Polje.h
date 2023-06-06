#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

enum Igrac{
    crveni = 1,
    zuti = -1,
    slobodno = 0,
};

class Polje {
public:
	Polje();
	~Polje();
	Igrac cijePolje();
    void zauzmi(Igrac a);
private:
    Igrac zauzeto;
};

Polje::Polje() {
    zauzeto = slobodno;
}

Polje::~Polje() {}

void Polje::zauzmi(Igrac a){
    zauzeto = a;
}

Igrac Polje::zauzmi(Igrac a){
    return zauzeto;
}
