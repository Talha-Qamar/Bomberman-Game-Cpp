#include "Wall.h"
using namespace sf;

Wall::Wall(int type, int gridX, int gridY,Texture& texture) : type(type) 
{
    sprite.setTexture(texture);
    sprite.setPosition(static_cast<int>(gridX * 60), static_cast<int>(gridY * 60));
}

void Wall::draw(RenderWindow& window) 
{
    window.draw(sprite);
}

void Wall::move() 
{
}

FloatRect Wall::getGlobalBounds() const 
{
    return sprite.getGlobalBounds();
}

int Wall::getType() const 
{
    return type;
}