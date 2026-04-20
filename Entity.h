#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class Entity 
{
public:
    virtual void draw(RenderWindow& window) = 0;
    virtual void move() = 0;
    virtual FloatRect getGlobalBounds() const = 0;
    virtual ~Entity() {}
};