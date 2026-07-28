#ifndef TESTGAME_WINDOWLAYER_H
#define TESTGAME_WINDOWLAYER_H

#include <SFML/Graphics/RenderWindow.hpp>

namespace GW {
    class Window {
    public:
        Window();

        bool IsOpen() const;
        void PollEvents();
        void Close();
        void Display();

        void SetView(const sf::Vector2f& player_pos);
        void InitView();
        void ToggleFullscreen();

        sf::RenderWindow window;

    private:
        void CreateWindow();

        bool fullscreen_{false};
        sf::View View_;
    };
}

#endif