#ifndef GUI_COMPONENTS_H
#define GUI_COMPONENTS_H

#include <SFML/Graphics.hpp>
#include "StringUtils.h"

// Note: Using SFML 3 structures.

class UIButton {
private:
    sf::RectangleShape shape;
    sf::Text text;
    bool isHovered;
    bool isPressed;
    bool clickHandled; // To prevent multiple triggers per single click

public:
    UIButton(sf::Vector2f position, sf::Vector2f size, const char* label, const sf::Font& font);
    
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void render(sf::RenderWindow& window) const;
    
    bool checkClick(); // Returns true once per click
    void setPosition(sf::Vector2f position);
};

class UIInputBox {
private:
    sf::RectangleShape shape;
    sf::Text text;
    char buffer[100];
    int length;
    bool isActive;

public:
    UIInputBox(sf::Vector2f position, sf::Vector2f size, const sf::Font& font);
    
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update(const sf::RenderWindow& window);
    void render(sf::RenderWindow& window) const;
    
    const char* getText() const;
    void clear();
    void setActive(bool active);
    bool getActive() const;
    void setPosition(sf::Vector2f position);
};

#endif
