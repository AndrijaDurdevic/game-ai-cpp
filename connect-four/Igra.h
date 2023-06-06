#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include "Prozor.h"
#include "Ploca.h"

class Igra {
public:
	Igra();
	~Igra();
	//void obradiUlaz();
	void update();
	void renderiraj();
	Prozor* dohvatiProzor() {
		return &p;
	}
private:
    Ploca* ploca;
	Faza faza;
	Prozor p;
};

void Igra::renderiraj() {
	p.ocisti();
	switch (faza) {
	case pocetak:
		p.crtajUvod();
		break;
	case classicMode:
		p.crtajPlocu1(ploca);
		p.crtajPotez1(ploca);
		break;
	case vsMode:
		p.crtajPlocu1(ploca);
		p.crtajPotez1(ploca);
		break;
	case kraj:
		p.crtajPlocu1(ploca);
		p.crtajPotez1(ploca);
		p.crtajKraj(ploca);
		break;
	}
	p.prikazi();
}

void Igra::update() {
	switch (faza) {
	case pocetak:
		faza = p.updatePocetak();
		break;
	case classicMode:
		p.update1(ploca);
		break;
	case vsMode:
		p.update2(ploca);
		break;
	case kraj:
		break;
	}
}

Igra::Igra() : p("Connect4", sf::Vector2u(1000, 800)) {
    ploca = new Ploca();
	faza = pocetak;
}

Igra::~Igra() {}