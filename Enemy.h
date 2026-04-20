#pragma once
#include "Entity.h"
#include <SFML/Graphics.hpp>
using namespace sf;

class Enemy : public Entity
{
private:
	int gridX, gridY;
	int direction;
	int speed;
	bool dead;
	bool moving;
	bool canMove;
	bool canMoveUp;
	bool canMoveDown;
	bool canMoveLeft;
	bool canMoveRight;
public:
	Sprite sprite;
	Enemy(Texture& texture);
	void draw(RenderWindow& window);
	void move()override;
	FloatRect getGlobalBounds() const override;
	void setDirection(int direction);
	void setSpeed(int speed);
	void setDead(bool dead);
	void setMoving(bool moving);
	void setCanMove(bool canMove);
	void setCanMoveUp(bool canMoveUp);
	void setCanMoveDown(bool canMoveDown);
	void setCanMoveLeft(bool canMoveLeft);
	void setCanMoveRight(bool canMoveRight);
	int getGridX() const;
	int getGridY() const;
	int getDirection() const;
	int getSpeed() const;
	bool isDead() const;
	bool isMoving() const;
	bool getCanMove() const;
	bool getCanMoveUp() const;
	bool getCanMoveDown() const;
	bool getCanMoveLeft() const;
	bool getCanMoveRight() const;
	//animate:
	void animate();
};