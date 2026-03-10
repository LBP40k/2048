#pragma once
#include <SFML/Graphics.hpp>
#include <string_view>
#include <functional>

static sf::Font font("Fonts/ClearSans-Regular.ttf");

class Button
{
public:
	Button(const sf::Vector2f& size, const sf::Vector2f& position, const std::function<void()>& func, std::string_view text);
	void handleEvent(const sf::RenderWindow& window);
	bool isMouseInside(const sf::RenderWindow& window) const;
	void OnClick() const;
	void draw(sf::RenderWindow& window) const;
private:
	sf::RectangleShape m_rect;
	std::function<void()> m_func;
	sf::Text m_text{ font };

	
};

