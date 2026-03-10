#include "Button.h"



Button::Button(const sf::Vector2f& size, const sf::Vector2f& position, const std::function<void()>& func, std::string_view text)
: m_rect{ size },m_func{ func }
{
	m_rect.setPosition(position);
	m_rect.setFillColor(sf::Color(122, 106, 79));
	m_text.setString(static_cast<std::string>(text));

	
	auto bounds = m_text.getLocalBounds();

	m_text.setOrigin(sf::Vector2f({
		bounds.position.x + bounds.size.x / 2.f,
		bounds.position.y + bounds.size.y / 2.f
		})
	);
	

	float scale = std::min(
		size.x / bounds.size.x,
		size.y / bounds.size.y
	);

	m_text.setScale({ scale,scale });

	m_text.setPosition(sf::Vector2f({
		position.x + size.x / 2.f,
		position.y + size.y / 2.f })
		);
}

bool Button::isMouseInside(const sf::RenderWindow& window) const
{
	sf::Vector2i mousePos = sf::Mouse::getPosition(window);
	return m_rect.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
}

void Button::handleEvent(const sf::RenderWindow& window)
{
	if (isMouseInside(window) && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		OnClick();
	}
}


void Button::OnClick() const
{
	m_func();
}

void Button::draw(sf::RenderWindow& window) const
{
	window.draw(m_rect);
	window.draw(m_text);
}
