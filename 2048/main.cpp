#include <SFML/Graphics.hpp>

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <functional>
#include <unordered_map>
#include <cmath>

#include "Random.h"
#include "Button.h"

namespace Settings
{
    const int gridPadding = 85;
    const int gridElementSize = 80;
    const int gridOffsetX = 200;
    const int gridOffsetY = 100;
    const std::unordered_map<int, sf::Color> colorMap =
    {
        {2,    sf::Color(238, 228, 218)},
        {4,    sf::Color(237, 224, 200)},
        {8,    sf::Color(242, 177, 121)},
        {16,   sf::Color(245, 149, 99)},
        {32,   sf::Color(246, 124, 95)},
        {64,   sf::Color(246, 94, 59)},
        {128,  sf::Color(237, 207, 114)},
        {256,  sf::Color(237, 204, 97)},
        {512,  sf::Color(237, 200, 80)},
        {1024, sf::Color(237, 197, 63)},
        {2048, sf::Color(237, 194, 46)},
        {4096, sf::Color(60, 58, 50)},
        {8192, sf::Color(60, 58, 50)}
    };
    
}


void handleEvents(sf::RenderWindow& window)
{
    while (const std::optional event = window.pollEvent())
    {

        if (event->is<sf::Event::Closed>())
            window.close();
    }
}

void drawToGrid(const int grid[4][4],sf::RenderTexture& gridTex)
{
    for (size_t y = 0; y < 4; y++)
    {
        for (size_t x = 0; x < 4; x++)
        {
            int num = grid[y][x];
            sf::RectangleShape rect({ Settings::gridElementSize,Settings::gridElementSize });


            if (num > 0)
            {
                if (Settings::colorMap.contains(num))
                {
                    rect.setFillColor(Settings::colorMap.at(num));
                }
                else
                {
                    rect.setFillColor(sf::Color(0,0,0));
                }
                
            }
            else
            {
                rect.setFillColor(sf::Color(220, 192, 179));
            }
            


            rect.setPosition({ static_cast<float>(Settings::gridPadding * x + Settings::gridOffsetX), static_cast<float>(y * Settings::gridPadding + Settings::gridOffsetY) });
            gridTex.draw(rect);

            if (num > 0)
            {
                sf::Font font("Fonts/ClearSans-Regular.ttf");

                auto rectPos = rect.getPosition();

                static sf::Text text(font);
                text.setString(std::to_string(num));
                text.setFillColor(sf::Color::White);
                text.setCharacterSize(40);

                auto bounds = text.getLocalBounds();
                
                text.setOrigin(sf::Vector2f({
                    bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f
                    })
                );

                float maxSize = Settings::gridElementSize * 0.8f;

                float scale = std::min(
                    maxSize / bounds.size.x,
                    maxSize / bounds.size.y
                );

                text.setScale({ scale,scale });

                text.setPosition(sf::Vector2f({
                    rectPos.x + Settings::gridElementSize / 2.f,
                    rectPos.y + Settings::gridElementSize / 2.f })
                );
                gridTex.draw(text);
            }
            
        }
    }
    gridTex.display();
}

void spawnTwoOnGrid(int grid[4][4])
{
    std::vector<sf::Vector2i> eligibleSquares{};
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            int value = grid[y][x];

            if (value == 0)
            {
                eligibleSquares.push_back({ x,y });
            }

        }
    }

    if (eligibleSquares.size() > 0)
    {
        sf::Vector2i selectedPos = eligibleSquares[Random::get(0, eligibleSquares.size() - 1)];
        grid[selectedPos.y][selectedPos.x] = 2;
    }
    
}

void shiftGridByDirectionHorizontal(int grid[4][4], int directionX)
{
    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            int value = grid[y][x];
            int currentX = x;

            if (value == 0)
                continue;

            while (true)
            {
                int nextX = currentX + directionX;

                if (nextX < 0 || nextX >= 4)
                    break;

                if (grid[y][nextX] == 0)
                {
                    grid[y][nextX] = grid[y][currentX];
                    grid[y][currentX] = 0;
                    currentX = nextX;
                }

                else if (grid[y][nextX] == grid[y][currentX])
                {
                    grid[y][nextX] *= 2;
                    grid[y][currentX] = 0;
                    break;
                }
                else
                {
                    break;
                }
            }
            
        }
    }
    spawnTwoOnGrid(grid);
}

void shiftGridByDirectionVertical(int grid[4][4], int directionY)
{
    int start = directionY > 0 ? 3 : 0;
    int end = directionY > 0 ? -1 : 4;
    int step = directionY > 0 ? -1 : 1;

    for (int x = 0; x < 4; x++)
    {
        for (int y = start; y != end; y += step)
        {
            if (grid[y][x] == 0)
                continue;

            int currentY = y;

            while (true)
            {
                int nextY = currentY + directionY;

                if (nextY < 0 || nextY >= 4)
                    break;

                if (grid[nextY][x] == 0)
                {
                    grid[nextY][x] = grid[currentY][x];
                    grid[currentY][x] = 0;
                    currentY = nextY;
                }
                else if (grid[nextY][x] == grid[currentY][x])
                {
                    grid[nextY][x] *= 2;
                    grid[currentY][x] = 0;
                    break;
                }
                else
                {
                    break;
                }
            }
        }
    }

    spawnTwoOnGrid(grid);
}

struct Game
{
    int grid[4][4]{};
    std::chrono::steady_clock::time_point lastKeyPressRight{};
    std::chrono::steady_clock::time_point lastKeyPressLeft{};
    std::chrono::steady_clock::time_point lastKeyPressUp{};
    std::chrono::steady_clock::time_point lastKeyPressDown{};

    bool onMenu = true;
};

void handleKeyPresses(Game& game)
{
    auto now = std::chrono::steady_clock::now();

    struct KeyAction {
        sf::Keyboard::Key key;
        std::chrono::steady_clock::time_point& lastPress;
        std::function<void()> action;
    };

    std::array<KeyAction, 4> actions = { {
        { sf::Keyboard::Key::Right, game.lastKeyPressRight, [&] { shiftGridByDirectionHorizontal(game.grid,  1); }},
        { sf::Keyboard::Key::Left,  game.lastKeyPressLeft,  [&] { shiftGridByDirectionHorizontal(game.grid, -1); }},
        { sf::Keyboard::Key::Up,    game.lastKeyPressUp,    [&] { shiftGridByDirectionVertical(game.grid,   -1); }},
        { sf::Keyboard::Key::Down,  game.lastKeyPressDown,  [&] { shiftGridByDirectionVertical(game.grid,    1); }},
    } };

    for (auto& [key, lastPress, action] : actions)
    {
        if (sf::Keyboard::isKeyPressed(key))
        {
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastPress).count();
            if (elapsed >= 250)
            {
                action();
                lastPress = now;
            }
        }
    }
}

void resetGame(Game& game)
{
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            game.grid[y][x] = 0;
        }
    }
    spawnTwoOnGrid(game.grid);
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "2048");
    Game game;

    int grid[4][4] = {
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
    };

    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
        {
            game.grid[y][x] = grid[y][x];
        }
    }

    sf::Clock clock;

    sf::RenderTexture gridTexture({ 1000,1000 });
    sf::Sprite gridSprite(gridTexture.getTexture());

    sf::Texture logoTexture("Images/2048.png");
    sf::Sprite logo(logoTexture);

    logo.setScale({ 0.45f,0.45f });
    logo.setPosition({ 290,200 });

    Button playButton({ 220,50 }, { 300,450 }, [&]() {
        game.onMenu = !game.onMenu;
        }, "Play!");

    Button newGame({ 100,50 }, { 500,50 }, [&]() {
        resetGame(game);
        }, "New Game");
    
    spawnTwoOnGrid(game.grid);
    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        handleEvents(window);
        
        handleKeyPresses(game);

        window.clear(sf::Color::Black);

        if (game.onMenu)
        {
            window.clear(sf::Color(255, 241, 176));
            playButton.handleEvent(window);
            playButton.draw(window);
            window.draw(logo);
            logo.setPosition({ 290.f, 200.f + static_cast<float>(std::sin(time * 0.5f) * 30.f) });
        }
        else 
        {
            drawToGrid(game.grid, gridTexture);
            window.draw(gridSprite);

            newGame.handleEvent(window);
            newGame.draw(window);
            
            
        }

        
        
        

        
        window.display();
    }
}