#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "stone.h"
#include "pilka.h"
#include "paletka.h"
#include "GameState.h"
enum class AppState {
    Menu,
    Playing,
};


class Game {
    private:
        const float WIDTH = 640.f;
        const float HEIGHT = 480.f;
        Pilka m_pilka;
        Paletka m_paletka;
        sf::Clock m_deltaClock;
        sf::RenderWindow m_window;
        std::vector<Stone> m_bloki;
        int m_klatki = 0;
        
        AppState m_state = AppState::Menu;
        std::vector<char> m_fontData; 
        GameState m_savedState;

        sf::Font m_font;
        sf::Text m_titleText;
        sf::Text m_playText;
        sf::Text m_loadText;
        sf::Text m_exitText;
        sf::Text m_scoreText;
        sf::Text m_highScore;
        int m_score = 0;
        int m_highscore = 0;
        bool m_playPressed = false;
        bool m_loadPressed = false;
        bool m_exitPressed = false;
        bool m_exit = false;

        void initBlocks();
        void resetGame();
        void proccesEvents();
        void update(sf::Time dt);
        void render();
        void updateHighscore();
    public:
        Game();
        void run();
};





