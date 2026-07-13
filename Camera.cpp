#include "Camera.h"
#include "Camera.h"

Camera::Camera(float width, float height, sf::Vector2f startPosition) : position(startPosition)
{
	view.setSize({ width, height });
	view.setCenter(position);
}

void Camera::update(const sf::Vector2f& ballPosition, const sf::Vector2f& ballVelocity) {
	position += ((ballPosition + ballVelocity * leadFactor) - position)* smoothing;
	view.setCenter(position);
}

sf::Vector2f Camera::getWorldMousePosition(sf::RenderWindow& window) {
	return window.mapPixelToCoords(sf::Mouse::getPosition(window), view);
}

sf::View& Camera::getView() { return view; };