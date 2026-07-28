#include "window.h"

GW::Window::Window() {
    CreateWindow();
}

void GW::Window::CreateWindow() {
    if (fullscreen_) {
        window.create(sf::VideoMode::getDesktopMode(), "Space Game", sf::Style::None, sf::State::Fullscreen);
    } else {
        window.create(sf::VideoMode({1000, 800}), "Space Game", sf::Style::Default);
    }
    window.setVerticalSyncEnabled(true);
    window.setView(View_);
}

void GW::Window::ToggleFullscreen() {
    fullscreen_ = !fullscreen_;
    CreateWindow();
}

bool GW::Window::IsOpen() const {
    return window.isOpen();
}

void GW::Window::Close() {
    window.close();
}

void GW::Window::PollEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::F11) {
                ToggleFullscreen();
            }

            if (keyPressed->code == sf::Keyboard::Key::Escape && fullscreen_) {
                ToggleFullscreen();
            }
        }
    }
}

void GW::Window::SetView(const sf::Vector2f& player_pos) {
    View_.setCenter(player_pos);
    window.setView(View_);
}

void GW::Window::InitView() {
    View_.setSize({1000.f, 1000.f});
    View_.setCenter({400.f, 400.f});
    window.setView(View_);
}

void GW::Window::Display() {
    window.display();
}