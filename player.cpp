#include "player.h"
#include <iostream>
using namespace std;
using namespace sf;

Player::Player(Texture& texture)
    : gridX(1), gridY(3), direction(0), speed(1), lives(3), score(0), dead(false), moving(false),
    canMove(true), canMoveUp(true), canMoveDown(true), canMoveLeft(true), canMoveRight(true)
{
    sprite.setTextureRect(sf::IntRect(0, 0, 64, 88));
    sprite.setTexture(texture);
    sprite.setScale(60.0f / 64.0f, 60.0f / 88.0f);
    sprite.setOrigin(0, 0);
    sprite.setPosition(static_cast<float>(gridX * 60), static_cast<float>(gridY * 60));
}

void Player::draw(RenderWindow& window)
{
    window.draw(sprite);
}

void Player::move()
{
    // This function can be used for grid-based movement logic if needed
}

FloatRect Player::getGlobalBounds() const
{
    return sprite.getGlobalBounds();
}

void Player::setDirection(int direction) { this->direction = direction; }
void Player::setSpeed(int speed) { this->speed = speed; }
void Player::setLives(int lives) { this->lives = lives; }
void Player::setScore(int score) { this->score = score; }
void Player::setDead(bool dead) { this->dead = dead; }
void Player::setMoving(bool moving) { this->moving = moving; }
void Player::setCanMove(bool canMove) { this->canMove = canMove; }
void Player::setCanMoveUp(bool canMoveUp) { this->canMoveUp = canMoveUp; }
void Player::setCanMoveDown(bool canMoveDown) { this->canMoveDown = canMoveDown; }
void Player::setCanMoveLeft(bool canMoveLeft) { this->canMoveLeft = canMoveLeft; }
void Player::setCanMoveRight(bool canMoveRight) { this->canMoveRight = canMoveRight; }
int Player::getGridX() const { return static_cast<int>(sprite.getPosition().x) / 60; }
int Player::getGridY() const { return static_cast<int>(sprite.getPosition().y) / 60; }
int Player::getDirection() const { return direction; }
int Player::getSpeed() const { return speed; }
int Player::getLives() const { return lives; }
int Player::getScore() const { return score; }
int Player::reduceLives() { return --lives; }
bool Player::isDead() const { return dead; }
bool Player::isMoving() const { return moving; }
bool Player::getCanMove() const { return canMove; }
bool Player::getCanMoveUp() const { return canMoveUp; }
bool Player::getCanMoveDown() const { return canMoveDown; }
bool Player::getCanMoveLeft() const { return canMoveLeft; }
bool Player::getCanMoveRight() const { return canMoveRight; }

void Player::animate()
{
    static int frame = 0;
    static int frameCounter = 0;
    frameCounter++;
    if (frameCounter >= 10)
    {
        frameCounter = 0;
        frame++;
        if (frame >= 4)
        {
            frame = 0;
        }
    }
    sprite.setTextureRect(sf::IntRect(frame * 64, direction * 88, 64, 88));
}