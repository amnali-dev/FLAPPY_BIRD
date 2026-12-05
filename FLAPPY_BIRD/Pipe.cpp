#include "Pipe.h"
#include "Globals.h"

Pipe::Pipe(int y_pos):sprite_up(texture_up),sprite_down(texture_down),
pipe_distance(15),move_speed(400)
{
	texture_up.loadFromFile("assets/pipe.png");
	texture_down.loadFromFile("assets/pipedown.png");
	sprite_up.setTexture(texture_up, true);
	sprite_down.setTexture(texture_down, true);

	sprite_up.setScale({ SCALE_FACTOR, SCALE_FACTOR });
	sprite_down.setScale({ SCALE_FACTOR, SCALE_FACTOR });

	sprite_up.setPosition({ static_cast<float>(WIN_WIDTH),static_cast<float>(y_pos) });
	sprite_down.setPosition({ static_cast<float>(WIN_WIDTH),static_cast<float>(y_pos - pipe_distance - sprite_down.getGlobalBounds().size.y) });
}

Pipe::Pipe(const Pipe& p):texture_up(p.texture_up),texture_down(p.texture_down),
sprite_up(texture_up),sprite_down(texture_down)
{
	sprite_up.setTexture(texture_up, true);
	sprite_down.setTexture(texture_down, true);

	sprite_up.setPosition(p.sprite_up.getPosition());
	sprite_down.setPosition(p.sprite_down.getPosition());

	//sprite_up.setScale(p.sprite_up.getScale());
	//sprite_down.setScale(p.sprite_down.getScale());

	pipe_distance = p.pipe_distance;
	move_speed = p.move_speed;
}

void Pipe::update(sf::Time& dt)
{
	sprite_up.move({ -move_speed * dt.asSeconds(),0.f });
	sprite_down.move({ -move_speed * dt.asSeconds(),0.f });
}

float Pipe::getRightBound()
{
	return sprite_down.getGlobalBounds().position.x+sprite_down.getGlobalBounds().size.x;
}

//assignment operator

Pipe& Pipe::operator=(const Pipe& p)
{
	if (this == &p)
		return *this;

	texture_up = p.texture_up;
	texture_down = p.texture_down;

	sprite_up.setTexture(texture_up, true);
	sprite_down.setTexture(texture_down, true);

	sprite_up.setPosition(p.sprite_up.getPosition());
	sprite_down.setPosition(p.sprite_down.getPosition());

	sprite_up.setScale(p.sprite_up.getScale());
	sprite_down.setScale(p.sprite_down.getScale());

	pipe_distance = p.pipe_distance;
	move_speed = p.move_speed;

	return *this;
}
