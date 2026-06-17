#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Board.h"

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

void drawBoard(sf::RenderWindow& window, const Board& board, sf::Font& font) {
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
                text.setFillColor(sf::Color(60, 58, 50));
                text.setStyle(sf::Text::Bold);

                sf::FloatRect textRect = text.getLocalBounds();
                text.setOrigin({ textRect.position.x + textRect.size.x / 2.0f,
                               textRect.position.y + textRect.size.y / 2.0f });
                text.setPosition({ x + 60, y + 60 });
                window.draw(text);
            }
        }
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
        // Если шрифт не загрузился — просто продолжим
    }

    while (window.isOpen()) {
        // Обработка событий
        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }

                // УПРАВЛЕНИЕ: WASD + Стрелки
                bool moved = false;
                if (keyPressed->code == sf::Keyboard::Key::A ||
                    keyPressed->code == sf::Keyboard::Key::Left) {
                    moved = board.moveLeft();
                }
                else if (keyPressed->code == sf::Keyboard::Key::D ||
                    keyPressed->code == sf::Keyboard::Key::Right) {
                    moved = board.moveRight();
                }
                else if (keyPressed->code == sf::Keyboard::Key::W ||
                    keyPressed->code == sf::Keyboard::Key::Up) {
                    moved = board.moveUp();
                }
                else if (keyPressed->code == sf::Keyboard::Key::S ||
                    keyPressed->code == sf::Keyboard::Key::Down) {
                    moved = board.moveDown();
                }

                // Если ход сделан — спавним новую плитку
                if (moved) {
                    board.spawnTile();
                }
            }
        }

        window.clear(sf::Color(250, 248, 239));

        // Отрисовка поля
        drawBoard(window, board, font);

        // Счёт
        sf::Text scoreText(font, "Счёт: " + std::to_string(board.getScore()), 28);
        scoreText.setFillColor(sf::Color(60, 58, 50));
        scoreText.setPosition({ 30, 30 });
        window.draw(scoreText);

        // Проверка победы
        bool win = false;
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (board.getTile(r, c) == 2048) {
                    win = true;
                }
            }
        }

        if (win) {
            sf::Text winText(font, "ПОБЕДА! 2048!", 48);
            winText.setFillColor(sf::Color(255, 215, 0));
            winText.setStyle(sf::Text::Bold);
            sf::FloatRect winRect = winText.getLocalBounds();
            winText.setOrigin({ winRect.position.x + winRect.size.x / 2.0f,
                              winRect.position.y + winRect.size.y / 2.0f });
            winText.setPosition({ 300, 350 });
            window.draw(winText);
        }

        // Проверка поражения
        if (!board.hasAvailableMoves()) {
            sf::Text loseText(font, "ИГРА ОКОНЧЕНА!", 48);
            loseText.setFillColor(sf::Color(255, 0, 0));
            loseText.setStyle(sf::Text::Bold);
            sf::FloatRect loseRect = loseText.getLocalBounds();
            loseText.setOrigin({ loseRect.position.x + loseRect.size.x / 2.0f,
                              loseRect.position.y + loseRect.size.y / 2.0f });
            loseText.setPosition({ 300, 350 });
            window.draw(loseText);
        }

        window.display();
    }

    return 0;
}