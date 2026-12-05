#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Bird.h"
#include "Pipe.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
class Game
{
public:
	Game(sf::RenderWindow& window);
	sf::RenderWindow& win;
	void startGameLoop();
private:
	Bird bird;
	bool is_enter_pressed, run_game,start_monitoring;
	const int move_speed = 270;
	sf::Texture bg_texture,ground_texture;
	sf::Sprite bg_sprite,ground_sprite1,ground_sprite2;
	void draw();
	void moveGround(sf::Time& dt);
	void doProcessing(sf::Time& dt);
	int pipe_counter, pipe_spawn_time,score;
	std::vector<Pipe> pipes;
	int rand_y ;  // min = 250 max= 550 
	void checkCollisions();
	sf::Font font;
	sf::Text restart_text,score_text;
	void restartGame();
	void checkScore();
	std::string toString(int sc);
	sf::SoundBuffer dead_sound_buffer,score_sound_buffer,flap_sound_buffer;
	sf::Sound dead_sound,score_sound,flap_sound;
};

