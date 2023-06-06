#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Ploca.h"
#include <stdlib.h>

class Prozor {
public:
	Prozor(); //1200 x 1000, "Prozor"
	Prozor(const std::string&, const sf::Vector2u&);
	void prebaciNaCijeli();
	void ocisti();
	//sf::Drawable&
	void crtajUvod();
	void crtajPlocu1(Ploca* ploca);
	void crtajPotez1(Ploca* ploca);
	void crtajKraj(Ploca* ploca);
	void crtajKraj2(Ploca* ploca);
	void prikazi();
	Faza updatePocetak();
	void update1(Ploca* ploca);
	void update2(Ploca* ploca);
	~Prozor();
	bool jelGotov() {
		return gotov;
	}
	bool jelCijeli() {
		return cijeliZaslon;
	}
	sf::Vector2u dohvatiVelicinu() {
		return velicina;
	}
private:
	void Stvori();
	void Unisti();
	void Postavi(const std::string&, const sf::Vector2u&);
	sf::RenderWindow prozor;
	sf::Vector2u velicina;
	std::string naslov;
	bool gotov;
	bool cijeliZaslon;
};

Faza Prozor::updatePocetak() {
	sf::Event event;

	sf::RectangleShape leftButton(sf::Vector2f(300, 150));
	leftButton.setFillColor(sf::Color::Magenta);
	leftButton.setPosition(150, 450);
	leftButton.setOutlineColor(sf::Color::Black);
	leftButton.setOutlineThickness(5);

	sf::RectangleShape rightButton(sf::Vector2f(300, 150));
	rightButton.setFillColor(sf::Color::Magenta);
	rightButton.setPosition(550, 450);
	rightButton.setOutlineColor(sf::Color::Black);
	rightButton.setOutlineThickness(5);

	while (prozor.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
			gotov = true;
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::F5)
			prebaciNaCijeli();
		else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
		{
			if (leftButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
			{
				return classicMode;
			}
			else if (rightButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))
			{
				return vsMode;
			}
		}
	}
	return pocetak;
}

void Prozor::update1(Ploca* ploca) {
	sf::Event event;
	while (prozor.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
			gotov = true;
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::F5)
			prebaciNaCijeli();
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Right && (ploca->getKraj() == 0)) {
			ploca->stupacPlus();
		}
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Left && (ploca->getKraj() == 0)) {
			ploca->stupacMinus();
		}
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Return
			&& ploca->dostupan_potez() && (ploca->getKraj() == 0)) {
			ploca->updateStupac();
		}
	}
}

void Prozor::update2(Ploca* ploca) {
	sf::Event event;
	while (prozor.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
			gotov = true;
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::F5)
			prebaciNaCijeli();
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Right && (ploca->getKraj() == 0)) {
			ploca->stupacPlus();
		}
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Left && (ploca->getKraj() == 0)) {
			ploca->stupacMinus();
		}
		else if (event.type == sf::Event::KeyPressed
			&& event.key.code == sf::Keyboard::Return
			&& ploca->dostupan_potez() && (ploca->getKraj() == 0)) {
			ploca->updateStupac();
			if(ploca->getKraj() == 0) ploca->updateOptimStupac();
		}
	}
}

void Prozor::prebaciNaCijeli() {
	cijeliZaslon = !cijeliZaslon;
	Unisti();
	Stvori();
}

Prozor::Prozor(const std::string& n, 
	const sf::Vector2u& v) {
	Postavi(n, v);
}

Prozor::Prozor() {
	Postavi("Prozor",sf::Vector2u(1000, 800));
}

Prozor::~Prozor() {
	Unisti();
}

void Prozor::Postavi(const std::string& n,
	const sf::Vector2u& v) {
	naslov = n;
	velicina = v;
	cijeliZaslon = false;
	gotov = false;
	//otvaranje prozora nakon popunjavanja postavki
	Stvori();
}

void Prozor::Stvori() {
	auto stil = (cijeliZaslon ? sf::Style::Fullscreen
		: sf::Style::Default);
	prozor.create(sf::VideoMode(velicina.x,
	velicina.y,32),naslov,stil);
}

void Prozor::Unisti() {
	prozor.close();
}

void Prozor::ocisti() {
	prozor.clear(sf::Color(200, 200, 200, 255));
}
void Prozor::crtajUvod() {
	sf::RectangleShape background(sf::Vector2f(1000, 800));
	background.setFillColor(sf::Color(235, 152, 52));
	prozor.draw(background);

	sf::RectangleShape overlay(sf::Vector2f(1000, 300));
	overlay.setPosition(0, 100);
	overlay.setFillColor(sf::Color::Magenta);
	overlay.setOutlineColor(sf::Color::Black);
	overlay.setOutlineThickness(7);
	prozor.draw(overlay);

	sf::Font font;
	if (!font.loadFromFile("INVASION2000.TTF"))
	{
		std::cout << "Failed to load resources.\n\n";
		return;
	}

	sf::Text naslov;
	naslov.setFont(font);
	naslov.setString("Connect 4");
	naslov.setCharacterSize(150);
	naslov.setStyle(sf::Text::Bold);
	naslov.setFillColor(sf::Color::Cyan);
	naslov.setOutlineColor(sf::Color::Black);
	naslov.setOutlineThickness(4);
	naslov.setPosition(80, 100);
	prozor.draw(naslov);

	sf::RectangleShape leftButton(sf::Vector2f(300, 150));
	leftButton.setFillColor(sf::Color::Magenta);
	leftButton.setPosition(150, 450);
	leftButton.setOutlineColor(sf::Color::Black);
	leftButton.setOutlineThickness(5);
	prozor.draw(leftButton);

	sf::Text leftText;
	leftText.setFont(font);
	leftText.setString("Player\n  vs\nPlayer");
	leftText.setCharacterSize(43);
	leftText.setStyle(sf::Text::Bold);
	leftText.setFillColor(sf::Color::Cyan);
	leftText.setOutlineColor(sf::Color::Black);
	leftText.setOutlineThickness(2);
	leftText.setPosition(225, 450);
	prozor.draw(leftText);

	sf::RectangleShape rightButton(sf::Vector2f(300, 150));
	rightButton.setFillColor(sf::Color::Magenta);
	rightButton.setPosition(550, 450);
	rightButton.setOutlineColor(sf::Color::Black);
	rightButton.setOutlineThickness(5);
	prozor.draw(rightButton);

	sf::Text rightText;
	rightText.setFont(font);
	rightText.setString("  Player\n    vs\nComputer");
	rightText.setCharacterSize(43);
	rightText.setStyle(sf::Text::Bold);
	rightText.setFillColor(sf::Color::Cyan);
	rightText.setOutlineColor(sf::Color::Black);
	rightText.setOutlineThickness(2);
	rightText.setPosition(590, 450);
	prozor.draw(rightText);
}

void Prozor::crtajPlocu1(Ploca* ploca) {
	sf::RectangleShape background(sf::Vector2f(1000, 800));
	background.setFillColor(sf::Color(235, 152, 52));
	prozor.draw(background);

	sf::RectangleShape board(sf::Vector2f(100*STUPCI, 100*RETCI));
	board.setFillColor(sf::Color::Blue);
	board.setOutlineColor(sf::Color::Black);
	board.setOutlineThickness(5);

	board.move(150, 100);
	prozor.draw(board);

	sf::CircleShape circle;
	circle.setRadius(38);
	circle.setPointCount(300);
	circle.setOutlineThickness(-3);
	circle.setOutlineColor(sf::Color::Black);
	circle.setOutlineThickness(-4);
	circle.setOutlineColor(sf::Color::Black);


	circle.move(150, 100);
	circle.move(0, 100 * RETCI);
	for (int i = 0; i < STUPCI; i++) {
		for (int j = 0; j < RETCI; j++) {
			//circle.setPosition(150 + 100 * i, 100 + 100 * j);
			circle.move(0, -100);
			circle.move(14, 14);
			if ((*ploca).getTable(i, j) == crveni)
				circle.setFillColor(sf::Color::Red);
			else if ((*ploca).getTable(i, j) == zuti)
				circle.setFillColor(sf::Color::Yellow);
			else
				circle.setFillColor(sf::Color::White);
			prozor.draw(circle);
			circle.move(-14, -14);
		}
		circle.move(100, 100 * RETCI);
	}
	if (ploca->getKraj() == 1) crtajKraj(ploca);
	if (ploca->getKraj() == -1) crtajKraj2(ploca);
}

void Prozor::crtajPotez1(Ploca* ploca) {
	sf::CircleShape circle;
	circle.setRadius(38);
	circle.setPointCount(300);
	circle.setOutlineThickness(-3);
	circle.setOutlineColor(sf::Color::Black);
	circle.setOutlineThickness(-4);
	circle.setOutlineColor(sf::Color::Black);
	if ((*ploca).getPotez() == crveni)
		circle.setFillColor(sf::Color::Red);
	else
		circle.setFillColor(sf::Color::Yellow);
	circle.move(150 + 100*ploca->getStupac(), 0);
	circle.move(14, 14);

	prozor.draw(circle);
}


void Prozor::crtajKraj(Ploca* ploca) {
	sf::Font font;
	if (!font.loadFromFile("gomarice_game_music_love.ttf"))
	{
		std::cout << "Failed to load resources.\n\n";
		return;
	}

	sf::Text naslov;
	naslov.setFont(font);
	if (ploca->getPotez() == crveni) {
		naslov.setString(" RED\nWINS");
		naslov.setOutlineColor(sf::Color::Red);
	}
	if (ploca->getPotez() == zuti) {
		naslov.setString(" ZUTI\nWINS");
		naslov.setOutlineColor(sf::Color::Yellow);
	}
	naslov.setCharacterSize(350);
	naslov.setPosition(50, 0);
	naslov.setStyle(sf::Text::Bold);
	naslov.setFillColor(sf::Color::Transparent);
	naslov.setOutlineThickness(-5);
	prozor.draw(naslov);
}

void Prozor::crtajKraj2(Ploca* ploca) {
	sf::Font font;
	if (!font.loadFromFile("gomarice_game_music_love.ttf"))
	{
		std::cout << "Failed to load resources.\n\n";
		return;
	}

	sf::Text naslov;
	naslov.setFont(font);
	naslov.setString("DRAW");
	naslov.setOutlineColor(sf::Color::White);
	naslov.setCharacterSize(330);
	naslov.setPosition(20, 10);
	naslov.setStyle(sf::Text::Bold);
	naslov.setFillColor(sf::Color::Transparent);
	naslov.setOutlineThickness(-5);
	prozor.draw(naslov);
}


void Prozor::prikazi() {
	prozor.display();
}