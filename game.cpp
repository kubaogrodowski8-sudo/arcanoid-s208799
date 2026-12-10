
#include <iostream>
#include <optional>
#include <algorithm>
#include <vector>
#include "game.h"


Game::Game()
   : m_window(sf::VideoMode({static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT)}), "Arkanoid"),
     m_paletka(WIDTH / 2.f, HEIGHT - 40.f, 100.f, 20.f, 8.f),
     m_pilka(WIDTH / 2.f, HEIGHT / 2.f, 2.f, 1.5f, 8.f),
     m_titleText(m_font, "ARKANOID", 54), m_playText(m_font, "GRAJ", 32), m_loadText(m_font, "WCZYTAJ", 32), m_exitText(m_font, "WYJDZ", 32), m_scoreText(m_font, "PUNKTY: 0", 22), m_highScore(m_font, "REKORD: 0", 22)
     {
        
    m_window.setFramerateLimit(60);

   if (!m_font.openFromFile("arial.ttf")) {
     std::cerr << "error czcionki" << std::endl;
}

    //napis glowny
    m_titleText.setFillColor(sf::Color::White);
    m_titleText.setStyle(sf::Text::Bold);
    sf::FloatRect titleBounds = m_titleText.getLocalBounds();
    m_titleText.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f, titleBounds.position.y + titleBounds.size.y / 2.f});
    m_titleText.setPosition({WIDTH / 2.f, HEIGHT / 2.f - 70.f});


    //graj
    m_playText.setFillColor(sf::Color::White);
    sf::FloatRect playBounds = m_playText.getLocalBounds();
    m_playText.setOrigin({playBounds.position.x + playBounds.size.x / 2.f, playBounds.position.y + playBounds.size.y / 2.f});
    m_playText.setPosition({WIDTH / 2.f, HEIGHT / 2.f + 20.f});


    //wyjdź
    m_exitText.setFillColor(sf::Color::White);
    sf::FloatRect exitBounds = m_exitText.getLocalBounds();
    m_exitText.setOrigin({exitBounds.position.x + exitBounds.size.x / 2.f, exitBounds.position.y + exitBounds.size.y / 2.f});
    m_exitText.setPosition({WIDTH / 2.f, HEIGHT / 2.f + 130.f});

    //score
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition({600.f, 12.f});


    //wczytaj
    m_loadText.setFillColor(sf::Color::White);
    sf::FloatRect loadBounds = m_loadText.getLocalBounds();
    m_loadText.setOrigin({loadBounds.position.x + loadBounds.size.x / 2.f, loadBounds.position.y + loadBounds.size.y / 2.f});
    m_loadText.setPosition({WIDTH / 2.f, HEIGHT / 2.f + 75.f});

    //rekord
    m_highScore.setFillColor(sf::Color(83, 250, 5));
    sf::FloatRect hsBounds = m_highScore.getLocalBounds();
    m_highScore.setPosition({500.f, 12.f});





    initBlocks();
}

    void Game::initBlocks() {
    m_bloki.clear();
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::resetGame() {
    m_score = 0;
    m_scoreText.setString("0");
    m_paletka.setPosition({WIDTH / 2.f, HEIGHT - 40.f});
    m_pilka.reset(WIDTH / 2.f, HEIGHT - 60.f, 4.f, 3.f);
    initBlocks();
}





void Game::run() {
    while (m_window.isOpen()) {
        proccesEvents();
        sf::Time dt = m_deltaClock.restart();
        update(dt);
        render();
    }
}

void Game::proccesEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
    }

    if (m_state == AppState::Menu) {
        if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePressed->button == sf::Mouse::Button::Left) {
                sf::Vector2f mousePos = m_window.mapPixelToCoords(mousePressed->position);
                
                if (m_playText.getGlobalBounds().contains(mousePos)) {
                    m_playPressed = true;
                    m_playText.setFillColor(sf::Color::Yellow);
                } else if (m_exitText.getGlobalBounds().contains(mousePos)) {
                    m_exitPressed = true;
                    m_exitText.setFillColor(sf::Color::Yellow);

                } else if (m_loadText.getGlobalBounds().contains(mousePos)) {
                    m_loadPressed = true;
                    m_loadText.setFillColor(sf::Color::Yellow);
                }
            }}     
                
                if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseReleased->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos = m_window.mapPixelToCoords(mouseReleased->position);
                if (m_playPressed && m_playText.getGlobalBounds().contains(mousePos)) {
                    m_state = AppState::Playing;
                    resetGame();
                 }else if (m_loadPressed && m_loadText.getGlobalBounds().contains(mousePos)) {
                        GameState loadedState;
                        if (loadedState.loadFromFile("zapis.txt")) {
                            const int ILOSC_KOLUMN = 6;
                            const float ROZMIAR_BLOKU_Y = 25.f;
                            const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

                            loadedState.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, m_score);
                            m_scoreText.setString(std::to_string(m_score));
                            m_state = AppState::Playing;
                            std::cout << "gra wczytana z pliku\n";
                        } else {
                            std::cerr << "blad pliku zapis.txt\n";
                        }
                    }
            
                else if (m_exitText.getGlobalBounds().contains(mousePos)) {
                    m_window.close();
                }
            m_playPressed = false;
            m_loadPressed = false;
            m_exitPressed = false;
            m_playText.setFillColor(sf::Color::White);
            m_loadText.setFillColor(sf::Color::White);
            m_exitText.setFillColor(sf::Color::White);
}}} else if (m_state == AppState::Playing) {
    if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::P) {
            m_savedState.capture(m_paletka, m_pilka, m_bloki, m_score);
            std::cout << "Zapisano gre, liczba blokow: " << m_savedState.getBlocks().size() << "\n";
} else if (keyPressed->code == sf::Keyboard::Key::F5) {
                    GameState currentState;
                    currentState.capture(m_paletka, m_pilka, m_bloki, m_score);
                    if (currentState.saveToFile("zapis.txt")) {
                        std::cout << "gra zapisana\n";
                    } else {
                        std::cerr << "blad zapisu gry do pliku!\n";
                    }
                }
}}}}



void Game::update(sf::Time dt) {
    if (m_state == AppState::Menu) {
        m_pilka.move();
        m_pilka.collideWalls(WIDTH, HEIGHT, true);
        return;
    }
    
    
    

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { m_paletka.moveLeft(); }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { m_paletka.moveRight(); }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka)) { std::cout << "HIT PADDLE\n"; }
    for (auto& blok : m_bloki) {
        if (m_pilka.collideStone(blok)) 
        { 
            m_score ++;
            m_scoreText.setString(std::to_string(m_score));
            std::cout << "HIT STONE\n"; 
            break;
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
        return s.isDestroyed();
    }), m_bloki.end());


    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS KONIEC GRY\n";
        updateHighscore();
        sf::sleep(sf::seconds(1.5f));
        m_pilka.reset(WIDTH / 2.f, HEIGHT - 2.f, 2.f, 1.5f);
        m_state = AppState::Menu;
    }

    if (m_bloki.empty()) {
        std::cout << "WYGRANA"<< "\n";
        updateHighscore();
        sf::sleep(sf::seconds(1.5f));
        m_pilka.reset(WIDTH / 2.f, HEIGHT / 2.f, 2.f, 1.5f);
        m_state = AppState::Menu;
        return;
    }
    
    m_klatki++;
    if (m_klatki == 20) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY() << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
        m_klatki = 0;
    }
}


void Game::updateHighscore() {
    if (m_score > m_highscore) {
        m_highscore = m_score;
        m_highScore.setString("REKORD: " + std::to_string(m_highscore));
        sf::FloatRect hsBounds = m_highScore.getLocalBounds();
    }
}



void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    
    if (m_state == AppState::Menu) {
        m_pilka.draw(m_window);
        m_window.draw(m_titleText);
        m_window.draw(m_playText);
        m_window.draw(m_loadText);
        m_window.draw(m_exitText);
        m_window.draw(m_highScore);
    } else {
        for (const auto& blok : m_bloki) {
            blok.draw(m_window);
        }
        m_paletka.draw(m_window);
        m_pilka.draw(m_window);
        m_window.draw(m_scoreText);
    }
    m_window.display();
}