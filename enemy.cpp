#include "Enemy.h"

Enemy::Enemy(sf::Texture& texture)
    : gridX(0), gridY(0), direction(0), speed(0), dead(false), moving(false),
    canMoveUp(true), canMoveDown(true), canMoveLeft(true), canMoveRight(true), canMove(true)
{
    sprite.setTexture(texture);
}

void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(sprite);
}

void Enemy::move()
{
    if (!canMove || dead) return;

    // Update position based on direction and speed
    switch (direction)
    {
    case 0: // Up
        if (canMoveUp) sprite.move(0, -speed);
        break;
    case 1: // Down
        if (canMoveDown) sprite.move(0, speed);
        break;
    case 2: // Left
        if (canMoveLeft) sprite.move(-speed, 0);
        break;
    case 3: // Right
        if (canMoveRight) sprite.move(speed, 0);
        break;
    }

    // Call animate method to update the sprite's texture rect
    //animate();
}

sf::FloatRect Enemy::getGlobalBounds() const
{
    return sprite.getGlobalBounds();
}

void Enemy::setDirection(int direction)
{
    this->direction = direction;
}

void Enemy::setSpeed(int speed)
{
    this->speed = speed;
}

void Enemy::setDead(bool dead)
{
    this->dead = dead;
}

void Enemy::setMoving(bool moving)
{
    this->moving = moving;
}

void Enemy::setCanMoveUp(bool canMoveUp)
{
    this->canMoveUp = canMoveUp;
}

void Enemy::setCanMoveDown(bool canMoveDown)
{
    this->canMoveDown = canMoveDown;
}

void Enemy::setCanMoveLeft(bool canMoveLeft)
{
    this->canMoveLeft = canMoveLeft;
}

void Enemy::setCanMoveRight(bool canMoveRight)
{
    this->canMoveRight = canMoveRight;
}

int Enemy::getGridX() const
{
    return gridX;
}

int Enemy::getGridY() const
{
    return gridY;
}

int Enemy::getDirection() const
{
    return direction;
}

int Enemy::getSpeed() const
{
    return speed;
}

bool Enemy::isDead() const
{
    return dead;
}

bool Enemy::isMoving() const
{
    return moving;
}

bool Enemy::getCanMoveUp() const
{
    return canMoveUp;
}

bool Enemy::getCanMoveDown() const
{
    return canMoveDown;
}

bool Enemy::getCanMoveLeft() const
{
    return canMoveLeft;
}

bool Enemy::getCanMoveRight() const
{
    return canMoveRight;
}

void Enemy::setCanMove(bool canMove)
{
	this->canMove = canMove;
}

bool Enemy::getCanMove() const
{
	return canMove;
}

//void Enemy::animate()
//{
//	static int frame = 0;
//	static int frameCounter = 0;
//	frameCounter++;
//	if (frameCounter >= 10)
//	{
//		frameCounter = 0;
//		frame++;
//		if (frame >= 3)
//		{
//			frame = 0;
//		}
//	}
//	sprite.setTextureRect(sf::IntRect(frame * 64, direction * 88, 64, 88));
//}