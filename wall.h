#pragma once
#include "Entity.h"
#include <SFML/Graphics.hpp>
using namespace sf;

const int FIXED = 1;
const int DESTRUCTIBLE = 2;

class Wall : public Entity 
{
private:
    int type; 
public:
    Sprite sprite;
    Wall(int type, int gridX, int gridY,Texture& texture);
    void draw(RenderWindow& window) override;
    void move() override; 
    FloatRect getGlobalBounds() const override;
    int getType() const;
};