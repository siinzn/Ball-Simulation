#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>

class Ball {
public:
	Ball(float radius, sf::Vector2f startPosition);

	void update
	(
		float dt, 
		const sf::Vector2f& mousePosition,
		float worldWidth, 
		float worldHeight
	);

	void draw(sf::RenderWindow& window);

	sf::Vector2f getPosition() const;
	sf::Vector2f getVelocity() const;
private:
	sf::CircleShape shape;

	sf::Vector2f position;
	sf::Vector2f velocity;
	sf::Vector2f acceleration;

	float radius;
	float speed{ 100.0f };
	float damping{ 0.98f };
};