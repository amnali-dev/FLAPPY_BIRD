#include "Game.h"
#include "Globals.h"
#include <iostream>
#include <sstream>

Game::Game(sf::RenderWindow& window) :win(window), bg_sprite(bg_texture),
ground_sprite1(ground_texture), ground_sprite2(ground_texture),
is_enter_pressed(false), run_game(true),
pipe_counter(71),pipe_spawn_time(70),
restart_text(font),score(0),score_text(font),
start_monitoring(false),dead_sound(dead_sound_buffer),score_sound(score_sound_buffer),flap_sound(flap_sound_buffer)
{
	win.setFramerateLimit(60);
	if (!bg_texture.loadFromFile("assets/bg.png")) {
		//std::cout << "Not loaded" << std::endl;
	}
	else {
		//std::cout << "loaded Successfully !!" << std::endl;
		bg_sprite.setTexture(bg_texture,true);
	}
	if (!ground_texture.loadFromFile("assets/ground.png")) {
		std::cout << "Ground Not loaded" << std::endl;
	}
	else {
		std::cout << "Ground loaded Successfully !!" << std::endl;
		ground_sprite1.setTexture(ground_texture, true);
		ground_sprite2.setTexture(ground_texture, true);
	}
	bg_sprite.setScale({ SCALE_FACTOR, SCALE_FACTOR });
	bg_sprite.setPosition({ 0.f, -350.f});
	ground_sprite1.setScale({ SCALE_FACTOR, SCALE_FACTOR });
	ground_sprite2.setScale({ SCALE_FACTOR, SCALE_FACTOR });
	ground_sprite1.setPosition({ 0.f,480.f });
	ground_sprite2.setPosition({ ground_sprite1.getGlobalBounds().size.x,480.f});   //(500,480)

	srand(time(0));

	font.openFromFile("assets/arial.ttf");
	restart_text.setFont(font);
	restart_text.setCharacterSize(30);   //set font size
	restart_text.setFillColor(sf::Color::Black);
	restart_text.setPosition({ 140.f,540.f });
	restart_text.setString("Restart Game!!");

	score_text.setFont(font);
	score_text.setCharacterSize(18);   //set font size
	score_text.setFillColor(sf::Color::Black);
	score_text.setPosition({ 15.f,15.f });
	score_text.setString("Score: 0");

	//sound

	dead_sound_buffer.loadFromFile("assets/sfx/dead.wav");
	dead_sound.setBuffer(dead_sound_buffer);

	score_sound_buffer.loadFromFile("assets/sfx/score.wav");
	score_sound.setBuffer(score_sound_buffer);

	flap_sound_buffer.loadFromFile("assets/sfx/flap.wav");
	flap_sound.setBuffer(flap_sound_buffer);
}

void Game::startGameLoop()
{     
	sf::Clock clock;
	while (win.isOpen()) {    //game loop
		sf::Time dt = clock.restart();
		while (std::optional<sf::Event> event = win.pollEvent()) {    //event loop
			if (event->is<sf::Event::Closed>()) {
				win.close();
			}
			if (event->is < sf::Event::KeyPressed>() && run_game) {
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Enter && ! is_enter_pressed) {
					is_enter_pressed = true;
					bird.setShouldFly(true);
				}
				if (event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space && is_enter_pressed) {
					bird.flapBird(dt);
					flap_sound.play();
				}

			}
			if (event->getIf<sf::Event::MouseButtonPressed>() && !run_game) {
				std::cout << "Mouse clicked!\n";
				if (event->getIf<sf::Event::MouseButtonPressed>()->button == sf::Mouse::Button::Left) {
					std::cout << "Left clicked!\n";
					if (restart_text.getGlobalBounds().contains({ sf::Vector2f(sf::Mouse::getPosition(win)) })) {
						std::cout << "Restart clicked!\n";
						restartGame();
					}
				}

			}
		}
		win.clear();
		
		doProcessing(dt);
		draw();
		win.display();
	}
}

void Game::draw()
{
	win.draw(bg_sprite);
	for (Pipe& pipe : pipes) {
		win.draw(pipe.sprite_up);
		win.draw(pipe.sprite_down);
	}
	win.draw(ground_sprite1);
	win.draw(ground_sprite2);
	win.draw(bird.bird_sprite);
	if (!run_game) {
		win.draw(restart_text);
	}
	win.draw(score_text);
}
void Game::moveGround(sf::Time& dt)
{
	ground_sprite1.move({ -move_speed*dt.asSeconds(),0.f});
	ground_sprite2.move({ -move_speed * dt.asSeconds(),0.f });
	if (ground_sprite1.getGlobalBounds().position.x + ground_sprite1.getGlobalBounds().size.x < 0) {
		ground_sprite1.setPosition({ ground_sprite2.getGlobalBounds().position.x + ground_sprite1.getGlobalBounds().size.x ,480.f });
	}
	if (ground_sprite2.getGlobalBounds().position.x + ground_sprite2.getGlobalBounds().size.x < 0) {
		ground_sprite2.setPosition({ ground_sprite1.getGlobalBounds().position.x + ground_sprite2.getGlobalBounds().size.x,480.f });
	}
}

void Game::doProcessing(sf::Time& dt)
{
	if (is_enter_pressed) {
		moveGround(dt);
		//bird.update(dt);

		if (pipe_counter > pipe_spawn_time) {
			rand_y = rand() % 201 + 250;  // min = 250 max= 550
			std::cout << rand_y << std::endl;     //remove it after testing
			pipes.push_back(Pipe(rand_y));
			pipe_counter = 0;
		}
		pipe_counter++;
		for (int i = 0;i < pipes.size();) {
			pipes[i].update(dt);
			if (pipes[i].getRightBound() < 0) {
				pipes.erase(pipes.begin() + i);
			}
			else i++;
		}
	checkCollisions();
	checkScore();
	}
	bird.update(dt);
}

void Game::checkCollisions()
{
	if (pipes.size() > 0) {
		if(pipes[0].sprite_up.getGlobalBounds().findIntersection(bird.bird_sprite.getGlobalBounds())
			|| pipes[0].sprite_down.getGlobalBounds().findIntersection(bird.bird_sprite.getGlobalBounds())
		    || bird.bird_sprite.getGlobalBounds().position.y >= 445) {
			is_enter_pressed = false;
			run_game = false;
			dead_sound.play();
		}
	}
}

void Game::restartGame()
{
	bird.resetBirdPosition();
	bird.setShouldFly(false);
	run_game = true;
	is_enter_pressed = false;
	pipe_counter = 71;
	pipes.clear();
	score = 0;
	score_text.setString("Score: 0");
}

void Game::checkScore()
{
	if (pipes.size() > 0) {
		if (!start_monitoring) {
			if (bird.bird_sprite.getGlobalBounds().position.x > pipes[0].sprite_down.getGlobalBounds().position.x
				&& bird.getRightBound() < pipes[0].getRightBound()) { //
				start_monitoring = true;
			}
		}
		else {
			if (bird.bird_sprite.getGlobalBounds().position.x > pipes[0].getRightBound()) {
				score++;
				score_sound.play();
				score_text.setString("Score: " + toString(score));
				start_monitoring = false;
			}
		}
	}
}


std::string Game::toString(int score)
{
	std::stringstream ss;
	ss << score;
	return ss.str();
}