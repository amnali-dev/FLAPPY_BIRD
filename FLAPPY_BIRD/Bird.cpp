#include "Bird.h"
#include "Globals.h"

Bird::Bird():gravity(10),flap_speed(250),anim_counter(0),texture_switch(1),
should_fly(false), bird_sprite(textures[0])
{
	textures[0].loadFromFile("assets/birddown.png");
	textures[1].loadFromFile("assets/birdup.png");
	bird_sprite.setTexture(textures[0], true);
	bird_sprite.setScale({ 1.2f,1.2f });
	resetBirdPosition();
}

void Bird::update(sf::Time& dt)
{
	if (bird_sprite.getGlobalBounds().position.y < 450 && should_fly) {
		if (anim_counter == 7) {
			bird_sprite.setTexture(textures[texture_switch], true);
			if (texture_switch)  texture_switch = 0;
			else texture_switch = 1;
			anim_counter = 0;
		}
		anim_counter++;
		velocity_y += gravity * dt.asSeconds();
		bird_sprite.move({ 0,velocity_y });
		if (bird_sprite.getGlobalBounds().position.y < 0) {
			bird_sprite.setPosition({ 100.f,0.f });
		}
	}
}

void Bird::flapBird(sf::Time& dt)
{
	velocity_y -= flap_speed * dt.asSeconds();
	//bird_sprite.move({ 0,-flap_speed * dt.asSeconds() });
}
float Bird::getRightBound()
{
	return bird_sprite.getGlobalBounds().position.x + bird_sprite.getGlobalBounds().size.x;
}


void Bird::resetBirdPosition()
{
	bird_sprite.setPosition({ 100.f,50.f });
	velocity_y = 0;
}

void Bird::setShouldFly(bool fly)
{
	should_fly = fly;
}