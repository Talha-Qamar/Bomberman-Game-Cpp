#include"portal.h"

using namespace sf;

Portal::Portal(Texture& texture, int gridX, int gridY) : gridX(gridX), gridY(gridY), visible(false)
{
	sprite.setTexture(texture);
	sprite.setScale(60.0f / texture.getSize().x, 60.0f / texture.getSize().y);
	sprite.setPosition(gridX * 60, gridY * 60); 
}

void Portal::draw(RenderWindow& window) 
{
	window.draw(sprite);
}

void Portal::move() 
{
}

FloatRect Portal::getGlobalBounds() const 
{
	return sprite.getGlobalBounds();
}

int Portal::getX() const 
{
	return gridX;
}

int Portal::getY() const 
{
	return gridY;
}

void Portal::setPosition(int x, int y) 
{
	gridX = x;
	gridY = y;
	sprite.setPosition(static_cast<int>(gridX * 60), static_cast<int>(gridY * 60));
}

void Portal::setVisible(bool visible) 
{
	sprite.setColor(visible ? Color::White : Color::Transparent);
}

bool Portal::isVisible() const 
{
	return sprite.getColor() == Color::White;
}