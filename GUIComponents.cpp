#include "GUIComponents.h"
#include <optional>

// =====================================================================
// Theme Colors (Dark Theme):
//   Background    : sf::Color(20, 20, 25)
//   Button Normal : sf::Color(45, 75, 130)
//   Button Hover  : sf::Color(60, 100, 180)
//   Button Press  : sf::Color(30, 50, 90)
//   Input BG      : sf::Color(45, 45, 55)
//   Input Text    : sf::Color::White
//   Input Border  : sf::Color(80, 80, 100)
//   Input Active  : sf::Color(100, 150, 255)
// =====================================================================

// UIButton Implementation
UIButton::UIButton(sf::Vector2f position, sf::Vector2f size, const char* label, const sf::Font& font) : text(font), clickHandled(false) {
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(sf::Color(45, 75, 130));   // Dark Blue
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color(70, 100, 160)); // Lighter blue border

    text.setString(label);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);

    // Center text in button
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin({textRect.position.x + textRect.size.x / 2.0f,
                   textRect.position.y + textRect.size.y / 2.0f});
    text.setPosition({position.x + size.x / 2.0f, position.y + size.y / 2.0f});

    isHovered = false;
    isPressed = false;
}

void UIButton::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    // Handled via update/checkClick
}

void UIButton::update(const sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    isHovered = shape.getGlobalBounds().contains(mousePosF);

    if (isHovered) {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            shape.setFillColor(sf::Color(30, 50, 90));   // Deep Blue pressed
            shape.setOutlineColor(sf::Color(50, 70, 110));
            isPressed = true;
        } else {
            shape.setFillColor(sf::Color(60, 100, 180)); // Brighter Blue hover
            shape.setOutlineColor(sf::Color(80, 120, 200));
            isPressed = false;
            clickHandled = false; // Reset when mouse is released
        }
    } else {
        shape.setFillColor(sf::Color(45, 75, 130));      // Dark Blue default
        shape.setOutlineColor(sf::Color(70, 100, 160));
        isPressed = false;
        clickHandled = false; // Reset if mouse leaves the button
    }
}

bool UIButton::checkClick() {
    if (isHovered && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        if (!clickHandled) {
            clickHandled = true;
            return true;
        }
    }
    // Note: clickHandled is reset in update() when the button is released or mouse leaves
    return false;
}

void UIButton::setPosition(sf::Vector2f position) {
    shape.setPosition(position);
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin({textBounds.position.x + textBounds.size.x / 2.f,
                    textBounds.position.y + textBounds.size.y / 2.f});
    text.setPosition({position.x + shape.getSize().x / 2.f,
                      position.y + shape.getSize().y / 2.f});
}

void UIButton::render(sf::RenderWindow& window) const {
    window.draw(shape);
    window.draw(text);
}


// UIInputBox Implementation
UIInputBox::UIInputBox(sf::Vector2f position, sf::Vector2f size, const sf::Font& font) : text(font) {
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(sf::Color(45, 45, 55));
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color(80, 80, 100)); // Dark gray border

    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);         // White text
    text.setPosition({position.x + 8.f, position.y + size.y / 2.0f - 11.f});

    buffer[0] = '\0';
    length = 0;
    isActive = false;
}

void UIInputBox::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (!isActive) return;

    if (const auto* textEvent = event.getIf<sf::Event::TextEntered>()) {
        uint32_t unicode = textEvent->unicode;

        if (unicode == 8 && length > 0) {  // Backspace
            length--;
            buffer[length] = '\0';
            text.setString(buffer);
        } else if (unicode >= 32 && unicode <= 126 && length < 99) {
            buffer[length] = static_cast<char>(unicode);
            length++;
            buffer[length] = '\0';
            text.setString(buffer);
        }
    }
}

void UIInputBox::update(const sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        if (shape.getGlobalBounds().contains(mousePosF)) {
            isActive = true;
            shape.setOutlineColor(sf::Color(100, 150, 255)); // Bright blue when active
            shape.setOutlineThickness(2.f);
        } else {
            isActive = false;
            shape.setOutlineColor(sf::Color(80, 80, 100));  // Dark gray when inactive
            shape.setOutlineThickness(1.f);
        }
    }
}

void UIInputBox::render(sf::RenderWindow& window) const {
    window.draw(shape);
    window.draw(text);
}

const char* UIInputBox::getText() const {
    return buffer;
}

void UIInputBox::clear() {
    buffer[0] = '\0';
    length = 0;
    text.setString(buffer);
}

void UIInputBox::setActive(bool active) {
    isActive = active;
    if (isActive) {
        shape.setOutlineColor(sf::Color(100, 150, 255));
        shape.setOutlineThickness(2.f);
    } else {
        shape.setOutlineColor(sf::Color(80, 80, 100));
        shape.setOutlineThickness(1.f);
    }
}

bool UIInputBox::getActive() const {
    return isActive;
}

void UIInputBox::setPosition(sf::Vector2f position) {
    shape.setPosition(position);
    text.setPosition({position.x + 8.f, position.y + shape.getSize().y / 2.0f - 11.f});
}
