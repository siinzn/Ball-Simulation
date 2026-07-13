#include "Ball.h"
#include "Ball.h"

Ball::Ball(float radius, sf::Vector2f startPosition) : radius(radius), position(startPosition)
{
	shape.setRadius(radius);
	shape.setFillColor(sf::Color(100, 250, 50));
	shape.setPosition(position);
}

void Ball::update(float dt, const sf::Vector2f& mousePosition, float worldWidth, float worldHeight) {

	sf::Vector2f accDirection = mousePosition - position;
	//float length = std::sqrt(accDirection.x * accDirection.x + accDirection.y * accDirection.y);
	acceleration = accDirection * speed;
	velocity += acceleration * dt;
	velocity *= damping;
	position += velocity * dt;

	//set boundaries
	if (position.x < 0)
		position.x = 0;
	else if (position.x + radius * 2 > worldWidth)
		position.x = worldWidth - radius * 2;

	if (position.y < 0)
		position.y = 0;
	else if (position.y + radius * 2 > worldHeight)
		position.y = worldHeight - radius * 2;

	shape.setPosition(position);
}

void Ball::draw(sf::RenderWindow& window) { window.draw(shape); };
sf::Vector2f Ball::getPosition() const { return position; };
sf::Vector2f Ball::getVelocity() const { return velocity; };
