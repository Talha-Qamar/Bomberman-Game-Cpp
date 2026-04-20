#pragma once
#include "Entity.h"
#include <SFML/Graphics.hpp>
using namespace sf;

class Portal : public Entity
{
private:
	int gridX, gridY;
	bool visible;
public:
	Sprite sprite;
	Portal(Texture& texture, int gridX, int gridY);
	void draw(RenderWindow& window) override;
	void move() override;
	FloatRect getGlobalBounds() const override;
	int getX() const;
	int getY() const;
	void setPosition(int x, int y);
	void setVisible(bool visible);
	bool isVisible() const;
};