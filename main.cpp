#include "Ball.h"
#include "Camera.h"

using namespace std;

int main()
{
	constexpr unsigned int WINDOW_WIDTH{ 800 };
	constexpr unsigned int WINDOW_HEIGHT{ 600 };

	constexpr float WORLD_WIDTH{ 3000.0f };
	constexpr float WORLD_HEIGHT{ 3000.0f };

	float ballRadius = 50.0f;
	float gridSize = 50.f;

	sf::Vector2f centerPosition = { WORLD_WIDTH / 2.f, WORLD_HEIGHT / 2.f };

	sf::VertexArray grid(sf::PrimitiveType::Lines);
	sf::Color gridColor(50, 50, 50);

	sf::RenderWindow window(
		sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }),
		"Ball Simulation", 
		sf::Style::Close, 
		sf::State::Windowed);

	Ball ball(ballRadius, centerPosition);
	Camera camera(WINDOW_WIDTH, WINDOW_HEIGHT, centerPosition);
	

	for (float x = 0;x <= WORLD_WIDTH;x += gridSize)
	{
		grid.append(sf::Vertex({ x,0 }, gridColor));
		grid.append(sf::Vertex({ x,WORLD_HEIGHT }, gridColor));
	}

	for (float y = 0;y <= WORLD_HEIGHT;y += gridSize)
	{
		grid.append(sf::Vertex({ 0,y }, gridColor));
		grid.append(sf::Vertex({ WORLD_WIDTH,y }, gridColor));
	}

	sf::RectangleShape overlay(
		{ (float)WINDOW_WIDTH,
		 (float)WINDOW_HEIGHT });

	overlay.setFillColor(sf::Color(0, 0, 0, 150));

	sf::Clock clock;

	clock.restart();
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}
			float dt = clock.restart().asSeconds();
			sf::Vector2f mouseWorld = camera.getWorldMousePosition(window);
			ball.update(dt, mouseWorld, WORLD_WIDTH, WORLD_HEIGHT);
			camera.update(ball.getPosition(), ball.getVelocity());

			//draw
			window.clear();
			window.setView(camera.getView());
			window.draw(grid);
			ball.draw(window);
			window.setView(window.getDefaultView());
			//window.draw(overlay); working on the overlay
			window.display();
		}
		return 0;
	}
