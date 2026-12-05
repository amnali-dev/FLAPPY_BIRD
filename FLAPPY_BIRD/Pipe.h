#pragma once
#include <SFML/Graphics.hpp>
class Pipe
{
	sf::Texture texture_up, texture_down;
	int pipe_distance, move_speed;
public:
	sf::Sprite sprite_up, sprite_down;
	Pipe(int y_pos);
	void update(sf::Time& dt);
	float getRightBound();
	Pipe(const Pipe& p);
	Pipe& operator=(const Pipe& p);
	bool scored = false;
};

