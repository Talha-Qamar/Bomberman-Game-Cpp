#pragma once
#include "Entity.h"
#include <SFML/Graphics.hpp>
using namespace sf;

class Bomb : public Entity 
{
private:
    float time;          
    float timeLimit;     
    bool exploded;      
    int gridX, gridY;    
    float expRadius;    
public:
    Sprite sprite;

    Bomb(Texture& texture, int gridX, int gridY, float timeLimit);
    void draw(RenderWindow& window) override;
    void move() override;
    FloatRect getGlobalBounds() const override;
    int getX() const;
    int getY() const;
    bool isExploded() const;
    void update(float deltaTime);
    float getExpRadius() const;
    //animate:
    void animate();
};