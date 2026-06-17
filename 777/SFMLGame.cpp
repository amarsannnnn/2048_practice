#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <Windows.h>
#include "Board.h"

using namespace std;

void fixConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

sf::Color getTileColor(int val) {
    switch (val) {
    case 0: return sf::Color(200, 190, 180);
    case 2: return sf::Color(238, 228, 218);
    case 4: return sf::Color(237, 224, 200);
    case 8: return sf::Color(242, 177, 121);
    case 16: return sf::Color(245, 149, 99);
    case 32: return sf::Color(246, 124, 95);
    case 64: return sf::Color(246, 94, 59);
    case 128: return sf::Color(237, 207, 114);
    case 256: return sf::Color(237, 204, 97);
    case 512: return sf::Color(237, 200, 80);
    case 1024: return sf::Color(237, 197, 63);
    case 2048: return sf::Color(237, 194, 46);
    default: return sf::Color(60, 58, 50);
    }
}

bool initFont(sf::Font& font) {
    std::string fontPaths[] = {
        "C:\\Windows\\Fonts\\arial.ttf",
        "C:\\Windows\\Fonts\\calibri.ttf",
        "C:\\Windows\\Fonts\\segoeui.ttf"
    };
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            cout << "Шрифт загружен! Путь: " << path << endl;
            return true;
        }
    }
    return false;
}

int main() {
    fixConsole();

    srand(static_cast<unsigned int>(time(nullptr)));

    Board board;
    board.spawnTile();
    board.spawnTile();

    sf::RenderWindow window(sf::VideoMode(600, 700), "2048");
    window.setFramerateLimit(60);

    sf::Font font;
    bool fontLoaded = initFont(font);

    int best = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                bool moved = false;

                if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A)
                    moved = board.moveLeft();
                if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D)
                    moved = board.moveRight();
                if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W)
                    moved = board.moveUp();
                if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
                    moved = board.moveDown();
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();

                if (moved) {
                    board.spawnTile();
                    if (board.getScore() > best)
                        best = board.getScore();
                }
            }
        }

        window.clear(sf::Color(250, 248, 239));

        if (fontLoaded) {
            sf::Text scoreText;
            scoreText.setFont(font);
            scoreText.setString("Score: " + to_string(board.getScore()));
            scoreText.setCharacterSize(28);
            scoreText.setFillColor(sf::Color(119, 110, 101));
            scoreText.setPosition(30, 20);
            window.draw(scoreText);

            sf::Text bestText;
            bestText.setFont(font);
            bestText.setString("Best: " + to_string(best));
            bestText.setCharacterSize(28);
            bestText.setFillColor(sf::Color(119, 110, 101));
            bestText.setPosition(30, 60);
            window.draw(bestText);
        }

        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++) {
                int val = board.getTile(r, c);
                float x = 30 + c * 135;
                float y = 100 + r * 135;

                sf::RectangleShape tile(sf::Vector2f(120, 120));
                tile.setPosition(x, y);
                tile.setFillColor(getTileColor(val));
                tile.setOutlineThickness(3);
                tile.setOutlineColor(sf::Color(187, 173, 160));
                window.draw(tile);

                if (val != 0 && fontLoaded) {
                    sf::Text num;
                    num.setFont(font);
                    num.setString(to_string(val));
                    num.setCharacterSize(36);
                    num.setFillColor(sf::Color(119, 110, 101));
                    num.setStyle(sf::Text::Bold);

                    sf::FloatRect rect = num.getLocalBounds();
                    num.setOrigin(rect.width / 2, rect.height / 2);
                    num.setPosition(x + 60, y + 60);
                    window.draw(num);
                }
            }
        }

        bool win = false;
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 4; c++)
                if (board.getTile(r, c) == 2048) win = true;

        if (win && fontLoaded) {
            sf::Text msg;
            msg.setFont(font);
            msg.setString("win!");
            msg.setCharacterSize(60);
            msg.setFillColor(sf::Color(255, 215, 0));
            msg.setStyle(sf::Text::Bold);
            sf::FloatRect rect = msg.getLocalBounds();
            msg.setOrigin(rect.width / 2, rect.height / 2);
            msg.setPosition(300, 370);
            window.draw(msg);
        }

        if (!board.hasAvailableMoves() && fontLoaded) {
            sf::Text msg;
            msg.setFont(font);
            msg.setString("game over");
            msg.setCharacterSize(50);
            msg.setFillColor(sf::Color(200, 0, 0));
            msg.setStyle(sf::Text::Bold);
            sf::FloatRect rect = msg.getLocalBounds();
            msg.setOrigin(rect.width / 2, rect.height / 2);
            msg.setPosition(300, 370);
            window.draw(msg);
        }

        window.display();
    }

    return 0;
}