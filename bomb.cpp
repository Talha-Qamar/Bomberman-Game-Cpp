#include "Bomb.h"
using namespace sf;

Bomb::Bomb(Texture& texture, int gridX, int gridY, float timeLimit): time(0), timeLimit(timeLimit), exploded(false), gridX(gridX), gridY(gridY) 
{
    sprite.setTexture(texture);
    sprite.setPosition(static_cast<float>(gridX * 60), static_cast<float>(gridY * 60));
    expRadius = 2;
}

void Bomb::draw(RenderWindow& window) 
{
    window.draw(sprite);
}

void Bomb::move() 
{
}

FloatRect Bomb::getGlobalBounds() const 
{
    return sprite.getGlobalBounds();
}

int Bomb::getX() const 
{
    return static_cast<int>(sprite.getPosition().x / 60);
}

int Bomb::getY() const 
{
    return static_cast<int>(sprite.getPosition().y / 60);
}

bool Bomb::isExploded() const 
{
    return exploded;
}

void Bomb::update(float deltaTime)
{
    if (!exploded) 
    {
        time =time + deltaTime;
        if (time >= timeLimit) 
        {
            exploded = true;
        }
    }
}

float Bomb::getExpRadius() const 
{
	return expRadius;
}

void Bomb::animate()
{
	static int frame = 0;
	static int frameCounter = 0;
	frameCounter++;
	if (frameCounter >= 10)
	{
		frameCounter = 0;
		frame++;
		if (frame >= 3)
		{
			frame = 0;
		}
		sprite.setTextureRect(IntRect(frame * 64, 0, 64, 64));
	}
}