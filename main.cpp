// sfmlpractice.cpp : Defines the entry point for the application.
//

#include "sfmlpractice.h"
#include "SFML/Window.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>

/*
-- Project Steps
Set up SFML - install it, link it to a C++ project, get a blank window opening
Draw a ball - a circle on screen, hardcoded position for now
Make it follow the mouse - ball position = mouse position every frame
Give the ball physics - velocity, acceleration toward mouse, damping/friction so it has weight
Set up a world - give your world some reference points (a grid, some static shapes) so camera movement is actually visible
Introduce the camera - look into sf::View, make it track the ball's position
Add camera smoothing - camera eases toward the ball instead of snapping
Add camera prediction - camera leads slightly in the direction the ball is moving
Add the vignette/dark overlay - outside the camera view goes dark
Polish the feel - tweak numbers until it feels satisfying
*/

using namespace std;

int main()
{
	sf::RenderWindow window;
	sf::CircleShape shape(50.0f);
	sf::Vector2f ballPosition{0,0};
	sf::Vector2f ballVeloctiy{0,0};
	sf::Vector2f ballAcceleration;
	sf::Clock clock;
	float speed = 300.f;
	float damping = 0.98f;
	
	window.create(sf::VideoMode({ 800, 600 }), "Ball Simulation", sf::Style::Close, sf::State::Windowed);
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		float dt = clock.restart().asSeconds();
		window.clear(sf::Color::Black);
		shape.setFillColor(sf::Color(100, 250, 50));

		//get mouse position. 
		sf::Vector2f mousePosition(sf::Vector2i(sf::Mouse::getPosition(window)));
		
		// acceleration direction - this is obv to point which direction the ball should move
		sf::Vector2f accDirection = mousePosition - ballPosition;
		float length = std::sqrt(accDirection.x * accDirection.x + accDirection.y * accDirection.y);

		// now we give the ball that acceleration direction times speed(pull strength) 
		ballAcceleration = accDirection * speed;
		// acceleration is change in velocity over time so velocity is acceleration * time. we need to get velocity to get position
		ballVeloctiy += ballAcceleration * dt;
		ballVeloctiy *= damping; // this is just to add friction 

		// velocity is displacement(positiion) over time. flip it and we can get postion of the ball using the velocity
		ballPosition += ballVeloctiy * dt; 
		shape.setPosition({ ballPosition });
		window.draw(shape);
		window.display();
	}
	return 0;
}
