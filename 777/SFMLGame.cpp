#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Board.h"
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

using namespace std;

sf::Color getTileColor(int value) {
    switch (value) {
    case 0:   return sf::Color(230, 240, 255);
    case 2:   return sf::Color(210, 230, 255);
    case 4:   return sf::Color(190, 220, 255);
    case 8:   return sf::Color(160, 200, 255);
    case 16:  return sf::Color(130, 180, 255);
    case 32:  return sf::Color(100, 160, 255);
    case 64:  return sf::Color(70, 140, 255);
    case 128: return sf::Color(100, 200, 255);
    case 256: return sf::Color(70, 180, 255);
    case 512: return sf::Color(50, 160, 255);
    case 1024:return sf::Color(30, 140, 255);
    case 2048:return sf::Color(255, 215, 0);
    default:  return sf::Color(60, 58, 50);
    }
}

int WinMain() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Board board;
    board.spawnTile();
    board.spawnTile();

    sf::RenderWindow window(sf::VideoMode({ 600, 700 }), "2048 - SFML");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        // ≈сли шрифт не загрузилс€ Ч просто продолжим
    }

    while (window.isOpen()) {
        // ќбработка событий (правильный синтаксис SFML 3)
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color(250, 248, 239));

        // –исуем сетку 4x4 с плитками
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                int val = board.getTile(r, c);
                float x = 30 + c * 135;
                float y = 100 + r * 135;

                sf::RectangleShape tile({ 120, 120 });
                tile.setPosition({ x, y });
                tile.setFillColor(getTileColor(val));
                tile.setOutlineThickness(3);
                tile.setOutlineColor(sf::Color(187, 173, 160));
                window.draw(tile);

                if (val != 0) {
                    sf::Text text(font, std::to_string(val), 36);
                    text.setFillColor(sf::Color(119, 110, 101));
                    text.setStyle(sf::Text::Bold);

                    sf::FloatRect textRect = text.getLocalBounds();
                    text.setOrigin({ textRect.position.x + textRect.size.x / 2.0f,
                                   textRect.position.y + textRect.size.y / 2.0f });
                    text.setPosition({ x + 60, y + 60 });
                    window.draw(text);
                }
            }
        }

        // —чЄт
        sf::Text scoreText(font, "—чЄт: " + std::to_string(board.getScore()), 28);
        scoreText.setFillColor(sf::Color(119, 110, 101));
        scoreText.setPosition({ 30, 30 });
        window.draw(scoreText);

        window.display();
    }

    return 0;
}