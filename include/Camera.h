#pragma once

#include <SFML/Graphics.hpp>

class Camera {
public:
	Camera(float width, float height, sf::Vector2f startPosition);

	void update(const sf::Vector2f& ballPosition, const sf::Vector2f& ballVelocity);
	sf::Vector2f getWorldMousePosition(sf::RenderWindow& window);

	sf::View& getView();
private:
	sf::View view;

	sf::Vector2f position;

	float smoothing{ 0.01f };
	float leadFactor{ 0.05f };
};