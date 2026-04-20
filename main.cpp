#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "wall.h"
#include "player.h"
#include "bomb.h"
#include "Enemy.h"
#include "portal.h"

using namespace std;
using namespace sf;

// Constants for game grid dimensions
const int gameGridWidth = 32;
const int gameGridHeight = 15;
const int numDestructibleWalls = 25;
const int numFixedWalls = 30;
const int maxBombs = 10;
const int numEnemies = 10;
int numLives = 3;


int gameGrid[gameGridHeight][gameGridWidth] = { 0 };
int cellHeight = 60, cellWidth = 60;

//function prototypes:
void initializeFixedWalls(Texture& fixedWallTexture);
void initializeDestructibleWalls(Texture& destructibleWallTexture);
bool checkCollision(Vector2f position, char direction);
void bombExplosion(Bomb* bomb, Wall* destructibleWalls[gameGridHeight][gameGridWidth], int gameGrid[gameGridHeight][gameGridWidth], Enemy* enemies[numEnemies]);
void printGameGrid();
bool isPlayerInExplosionRange(const Player& player, const Bomb& bomb);
void initializeEnemies(Texture& enemyTexture);
void moveEnemies(float deltaTime);
bool playerInEnemyRange(Player& player, Enemy& enemy);
bool enemyInBombRange(Enemy& enemy, Bomb& bomb);
void placePortal(Portal& portal);
bool playerInPortalRange(Player& player, Portal& portal);

Wall* fixedWalls[gameGridHeight][gameGridWidth] = { nullptr };
Wall* destructibleWalls[gameGridHeight][gameGridWidth] = { nullptr };
Bomb* bombs[maxBombs] = { nullptr };
Enemy* enemies[numEnemies] = { nullptr };
Portal* gamePortal = nullptr;

void initializeFixedWalls(Texture& fixedWallTexture)
{
    for (int y = 0; y < gameGridHeight; ++y)
    {
        for (int x = 0; x < gameGridWidth; ++x)
        {
            if ((x % 2 == 0 && y % 2 == 0) || y == 0 || x == 0 || y == gameGridHeight - 1 || x == gameGridWidth - 1)
            {
                fixedWalls[y][x] = new Wall(FIXED, x, y, fixedWallTexture);
                gameGrid[y][x] = 1;
            }
        }
    }
}

void initializeDestructibleWalls(Texture& destructibleWallTexture)
{
    for (int i = 0; i < numDestructibleWalls; ++i)
    {
        int x, y;
        bool validPosition;
        do
        {
            x = rand() % (gameGridWidth - 2) + 1;
            y = rand() % (gameGridHeight - 2) + 1;
            validPosition = (gameGrid[y][x] == 0);
        } while (!validPosition);
        destructibleWalls[y][x] = new Wall(DESTRUCTIBLE, x, y, destructibleWallTexture);
        gameGrid[y][x] = 2;
    }
}

bool checkCollision(Vector2f position, char direction)
{
    int gridX = -1, gridY = -1;
    switch (direction)
    {
    case 'U':
        gridX = static_cast<int>(position.x + cellWidth / 2) / cellWidth;
        gridY = static_cast<int>(position.y - 1) / cellHeight;
        break;

    case 'D':
        gridX = static_cast<int>(position.x + cellWidth / 2) / cellWidth;
        gridY = static_cast<int>(position.y + cellHeight) / cellHeight;
        break;

    case 'L':
        gridX = static_cast<int>(position.x - 1) / cellWidth;
        gridY = static_cast<int>(position.y + cellHeight / 2) / cellHeight;
        break;

    case 'R':
        gridX = static_cast<int>(position.x + cellWidth) / cellWidth;
        gridY = static_cast<int>(position.y + cellHeight / 2) / cellHeight;
        break;
    }

    if (gridX >= 0 && gridX < gameGridWidth && gridY >= 0 && gridY < gameGridHeight && (gameGrid[gridY][gridX] == 1 || gameGrid[gridY][gridX] == 2))
    {
        return true;
    }

    return false;
}

void bombExplosion(Bomb* bomb, Wall* destructibleWalls[gameGridHeight][gameGridWidth], int gameGrid[gameGridHeight][gameGridWidth], Enemy* enemies[numEnemies])
{
    int bombGridX = bomb->getX();
    int bombGridY = bomb->getY();

    const int dx[] = { 0, 0, -1, 1 };
    const int dy[] = { -1, 1, 0, 0 };
    for (int i = 0; i < 4; ++i)
    {
        int newX = bombGridX + dx[i];
        int newY = bombGridY + dy[i];
        if (newX >= 0 && newX < gameGridWidth && newY >= 0 && newY < gameGridHeight)
        {
            if (destructibleWalls[newY][newX] != nullptr)
            {
                if (gamePortal != nullptr && gamePortal->getX() == newX && gamePortal->getY() == newY)
                {
                    gamePortal->setVisible(true);
                }

                delete destructibleWalls[newY][newX];
                destructibleWalls[newY][newX] = nullptr;
                gameGrid[newY][newX] = 0;
            }
        }
    }

    for (int i = 0; i < numEnemies; ++i)
    {
        if (enemies[i] != nullptr && enemyInBombRange(*enemies[i], *bomb))
        {
            delete enemies[i];
            enemies[i] = nullptr;
        }
    }
}


void printGameGrid()
{
    for (int y = 0; y < gameGridHeight; ++y)
    {
        for (int x = 0; x < gameGridWidth; ++x)
        {
            if (bombs[0] != nullptr && bombs[0]->getX() == x && bombs[0]->getY() == y)
            {
                cout << " B ";
            }
            else if (gameGrid[y][x] == 1)
            {
                cout << " F ";
            }
            else if (gameGrid[y][x] == 2)
            {
                cout << " D ";
            }
            else if (gameGrid[y][x] == 3)
            {
                cout << " E ";
            }
            else if (gameGrid[y][x] == 4)
			{
				cout << " P ";
			}
            else
            {
                cout << " . ";
            }
        }
        cout << endl;
    }
}

bool isPlayerInExplosionRange(const Player& player, const Bomb& bomb)
{
    int playerX = static_cast<int>(player.sprite.getPosition().x / cellWidth);
    int playerY = static_cast<int>(player.sprite.getPosition().y / cellHeight);

    int bombX = bomb.getX();
    int bombY = bomb.getY();

    float explosionRadius = bomb.getExpRadius();

    int dx = playerX - bombX;
    int dy = playerY - bombY;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    return (dx <= explosionRadius && dy <= explosionRadius);
}

void initializeEnemies(Texture& enemyTexture)
{
    for (int i = 0; i < numEnemies; ++i)
    {
        int x, y;
        bool validPosition;
        do
        {
            x = rand() % (gameGridWidth - 2) + 1;
            y = rand() % (gameGridHeight - 2) + 1;
            validPosition = (gameGrid[y][x] == 0 && gameGrid[y][x] != 1 && gameGrid[y][x] != 2);
        } while (!validPosition);
        enemies[i] = new Enemy(enemyTexture);
        enemies[i]->sprite.setScale(60.0f / enemyTexture.getSize().x, 60.0f / enemyTexture.getSize().y);
        enemies[i]->sprite.setPosition(static_cast<float>(x * cellWidth), static_cast<float>(y * cellHeight)); // Cast to float
        gameGrid[y][x] = 3;
    }
}

void moveEnemies(float deltaTime)
{
    const float enemySpeed = 100.0f;
    const float movementThreshold = cellWidth / 2.0f;

    for (int i = 0; i < numEnemies; ++i)
    {
        if (enemies[i] != nullptr)
        {
            Vector2f position = enemies[i]->sprite.getPosition();
            Vector2f newPosition = position;

            if (enemies[i]->getDirection() == -1)
            {
                int direction = rand() % 4;
                enemies[i]->setDirection(direction);
            }
            else
            {
                int direction = enemies[i]->getDirection();

                switch (direction)
                {
                case 0:
                    newPosition.y -= enemySpeed * deltaTime;
                    if (checkCollision(newPosition, 'U'))
                    {
                        enemies[i]->setDirection((direction + 1) % 4);
                        newPosition = position;
                    }
                    break;
                case 1:
                    newPosition.y += enemySpeed * deltaTime;
                    if (checkCollision(newPosition, 'D'))
                    {
                        enemies[i]->setDirection((direction + 1) % 4);
                        newPosition = position;
                    }
                    break;
                case 2:
                    newPosition.x -= enemySpeed * deltaTime;
                    if (checkCollision(newPosition, 'L'))
                    {
                        enemies[i]->setDirection((direction + 1) % 4);
                        newPosition = position;
                    }
                    break;
                case 3:
                    newPosition.x += enemySpeed * deltaTime;
                    if (checkCollision(newPosition, 'R'))
                    {
                        enemies[i]->setDirection((direction + 1) % 4);
                        newPosition = position;
                    }
                    break;
                }
                enemies[i]->sprite.setPosition(newPosition);
               // enemies[i]->animate();
            }
            if (fabs(enemies[i]->sprite.getPosition().x - position.x) >= movementThreshold ||
                fabs(enemies[i]->sprite.getPosition().y - position.y) >= movementThreshold)
            {
                enemies[i]->setDirection(-1);
            }
        }
    }
}

bool playerInEnemyRange(Player& player, Enemy& enemy)
{
    FloatRect playerBounds = player.getGlobalBounds();
    FloatRect enemyBounds = enemy.getGlobalBounds();

    float collisionPadding = 5.0f;
    playerBounds.left += collisionPadding;
    playerBounds.top += collisionPadding;
    playerBounds.width -= 2 * collisionPadding;
    playerBounds.height -= 2 * collisionPadding;

    return playerBounds.intersects(enemyBounds);
}

bool enemyInBombRange(Enemy& enemy, Bomb& bomb)
{
    int enemyX = static_cast<int>(enemy.sprite.getPosition().x / cellWidth);
    int enemyY = static_cast<int>(enemy.sprite.getPosition().y / cellHeight);

    int bombX = bomb.getX();
    int bombY = bomb.getY();

    float explosionRadius = bomb.getExpRadius();

    int dx = enemyX - bombX;
    int dy = enemyY - bombY;

    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;

    return (dx <= explosionRadius && dy <= explosionRadius);

}

void placePortal(Portal& portal)
{
    int x, y;
    bool validPosition;
    do
    {
        x = rand() % (gameGridWidth - 2) + 1;
        y = rand() % (gameGridHeight - 2) + 1;
        validPosition = (gameGrid[y][x] == 2);
    } while (!validPosition);
    portal.setPosition(x, y);
    portal.setVisible(false); 
    gamePortal = &portal;
}

bool playerInPortalRange(Player& player, Portal& portal)
{
    FloatRect playerBounds = player.getGlobalBounds();
	FloatRect portalBounds = portal.getGlobalBounds();

	return playerBounds.intersects(portalBounds);
}

void saveToFile()
{

}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    VideoMode desktop = VideoMode::getDesktopMode();
    RenderWindow window(desktop, "The Legend of Bomberman: A Hero's Journey");

    Texture iconTexture, backgroundTexture, fixedWallTexture, destructibleWallTexture, playerTexture, bombTexture, enemyTexture, portalTexture;

    if (!iconTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Menu/title_titletext.png") ||
        !backgroundTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Blocks/BackgroundTile.png") ||
        !fixedWallTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Blocks/SolidBlock.png") ||
        !destructibleWallTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Blocks/ExplodableBlock.png") ||
        !playerTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Bomberman/Front/Bman_F_f00.png") ||
        !bombTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Bomb/Bomb_f02.png") ||
        !enemyTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Creep/Front/Creep_F_f00.png") ||
        !portalTexture.loadFromFile("D:/Bomberman/SFML GAME/Sprites/Blocks/Portal.png"))
    {
        cout << "Error loading textures" << endl;
        return -1;
    }

    Sprite iconSprite(iconTexture);
    Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setScale(1920.0f / backgroundTexture.getSize().x, 1080.0f / backgroundTexture.getSize().y );
    iconSprite.setOrigin(iconTexture.getSize().x / 2.0f, iconTexture.getSize().y / 2.0f);
    iconSprite.setPosition(desktop.width / 2.0f, desktop.height / 2.0f);
    bool showIcon = true;

    Portal portal(portalTexture, 0, 0);
    initializeFixedWalls(fixedWallTexture);
    initializeDestructibleWalls(destructibleWallTexture);
    placePortal(portal); 
    initializeEnemies(enemyTexture);

    Player playerSprite(playerTexture);
    playerSprite.sprite.setScale(60.0f / playerTexture.getSize().x, 60.0f / playerTexture.getSize().y);
    playerSprite.sprite.setPosition(60.0f, 60.0f);
    playerSprite.setLives(numLives);
    Clock gameClock, deltaClock;
    float playerSpeed = 200.0f;
    bool bombPlaced = false;

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed || Keyboard::isKeyPressed(Keyboard::Escape) || playerSprite.getLives() == 0 || playerInPortalRange(playerSprite,portal))
            {
                window.close();
                cout<< "Player Wins...Game Over!" << endl;
            }
        }

        float deltaTime = deltaClock.restart().asSeconds();

        // Check player and enemy collisions
        bool playerHit = false;
        for (int i = 0; i < numEnemies; ++i)
        {
            if (enemies[i] != nullptr && playerInEnemyRange(playerSprite, *enemies[i]))
            {
                playerHit = true;
                break;
            }
        }

        // End the game only if a collision is confirmed
        if (playerHit)
        {
            playerSprite.setLives(playerSprite.getLives() - 1);
            if (playerSprite.getLives() == 0)
            {
                cout << "Player loses a life! Lives left: " << playerSprite.getLives() << endl;
                window.close();
                cout << "Game Over!" << endl;
            }
        }
        Vector2f playerPosition = playerSprite.sprite.getPosition();
        Vector2f newPosition = playerPosition;
        Vector2f movement(0.0f, 0.0f);

        if (showIcon)
        {
            if (gameClock.getElapsedTime().asSeconds() >= 2.0f)
            {
                showIcon = false;
                gameClock.restart();
            }
        }
        else
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                newPosition.x -= playerSpeed * deltaTime;
                if (!checkCollision(newPosition, 'L'))
                {
                    movement.x -= playerSpeed * deltaTime;
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                newPosition.x += playerSpeed * deltaTime;
                if (!checkCollision(newPosition, 'R'))
                {
                    movement.x += playerSpeed * deltaTime;
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                newPosition.y -= playerSpeed * deltaTime;
                if (!checkCollision(newPosition, 'U'))
                {
                    movement.y -= playerSpeed * deltaTime;
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                newPosition.y += playerSpeed * deltaTime;
                if (!checkCollision(newPosition, 'D'))
                {
                    movement.y += playerSpeed * deltaTime;
                }
            }

            playerSprite.sprite.move(movement);

            if (Keyboard::isKeyPressed(Keyboard::Space) && !bombPlaced)
            {
                bombPlaced = true;
                int playerGridX = static_cast<int>(playerPosition.x + cellWidth / 2) / cellWidth;
                int playerGridY = static_cast<int>(playerPosition.y + cellHeight / 2) / cellHeight;
                bombs[0] = new Bomb(bombTexture, playerGridX, playerGridY, 3.0f);
            }

            moveEnemies(deltaTime);
            window.clear();
            window.draw(backgroundSprite);

            for (int y = 0; y < gameGridHeight; ++y)
            {
                for (int x = 0; x < gameGridWidth; ++x)
                {
                    if (fixedWalls[y][x] != nullptr)
                    {
                        fixedWalls[y][x]->draw(window);
                    }
                }
            }

            for (int y = 0; y < gameGridHeight; ++y)
            {
                for (int x = 0; x < gameGridWidth; ++x)
                {
                    if (destructibleWalls[y][x] != nullptr)
                    {
                        destructibleWalls[y][x]->draw(window);
                    }
                }
            }

            for (int i = 0; i < maxBombs; ++i)
            {
                if (bombs[i] != nullptr)
                {
                    bombs[i]->update(deltaTime);
                    bombs[i]->draw(window);

                    if (bombs[i]->isExploded())
                    {
                        bombExplosion(bombs[i], destructibleWalls, gameGrid, enemies);
                        if (isPlayerInExplosionRange(playerSprite, *bombs[i]))
                        {
                            playerSprite.reduceLives();
                            cout << "Player hit by bomb!" << endl;
                        }
                        delete bombs[i];
                        bombs[i] = nullptr;
                        bombPlaced = false;
                    }
                }
            }

            for (int i = 0; i < numEnemies; ++i)
            {
                if (enemies[i] != nullptr)
                {
                    enemies[i]->draw(window);
                    if (playerInEnemyRange(playerSprite, *enemies[i]))
                    {
                        playerSprite.reduceLives();
                        cout << "Player hit by enemy!" << endl;
                    }

                }
            }

            if (playerSprite.getLives() == 0)
            {
                cout << "Game Over!" << endl;
                window.close();
            }

            window.draw(playerSprite.sprite);
            if (gamePortal != nullptr && gamePortal->isVisible())
            {
                gamePortal->draw(window);
            }

            for (int i = 0; i < numEnemies; ++i)
            {
                if (enemies[i] != nullptr)
                {
                    window.draw(enemies[i]->sprite);
                }
            }
        }

        if (showIcon)
        {
            window.draw(iconSprite);
        }

        window.display();
       // printGameGrid();
        //cout << endl;
    }

    for (int y = 0; y < gameGridHeight; ++y)
    {
        for (int x = 0; x < gameGridWidth; ++x)
        {
            if (fixedWalls[y][x] != nullptr)
            {
                delete fixedWalls[y][x];
            }
            if (destructibleWalls[y][x] != nullptr)
            {
                delete destructibleWalls[y][x];
            }
        }
    }

    for (int i = 0; i < maxBombs; ++i)
    {
        if (bombs[i] != nullptr)
        {
            delete bombs[i];
        }
    }

    for (int i = 0; i < numEnemies; ++i)
    {
        if (enemies[i] != nullptr)
        {
            delete enemies[i];
        }
    }

    return 0;
}