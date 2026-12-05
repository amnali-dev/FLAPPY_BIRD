#pragma once
#include <SFML/Graphics.hpp>
class Bird
{
private:
	sf::Texture textures[2];
	const int gravity ;
	const int flap_speed;
	float velocity_y;
	int anim_counter, texture_switch;   //texture switch = img switch
	bool should_fly;
public:
	sf::Sprite bird_sprite;
	Bird();
	void setShouldFly(bool fly);
	void flapBird(sf::Time& dt);
	void resetBirdPosition();
	void update(sf::Time& dt);
	float getRightBound();
};

