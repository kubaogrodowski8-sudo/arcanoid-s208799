#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

struct BlockData {
    float x, y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;
    int score = 0;

public:
    GameState() = default;

    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki, int currentScore) {
        paddlePosition = {paletka.getX(), paletka.getY()};
        ballPosition = {pilka.getX(), pilka.getY()};
        ballVelocity = {pilka.getVx(), pilka.getVy()};
        score = currentScore;

        blocks.clear();
        blocks.reserve(bloki.size());
        for (const auto& blok : bloki) {
            if (!blok.isDestroyed()) {
                blocks.push_back({
                    blok.getPosition().x,
                    blok.getPosition().y,
                    blok.getHP()
                });
            }
        }
    }

    bool saveToFile(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";
        file << "SCORE " << score << "\n";
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string label;

        if (!(file >> label >> paddlePosition.x >> paddlePosition.y) || label != "PADDLE") {
            return false;
        }

        if (!(file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) || label != "BALL") {
            return false;
        }

        if (!(file >> label >> score) || label != "SCORE") {
            return false;
        }

        int blocksCount = 0;
        if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT") {
            return false;
        }

        blocks.clear();
        blocks.reserve(blocksCount);
        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp;
            if (!(file >> x >> y >> hp)) {
                return false;
            }
            blocks.push_back({x, y, hp});
        }

        file.close();
        return true;
    }

    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize, int& outScore) const {
        p.setPosition(paddlePosition);
        b.reset(ballPosition.x, ballPosition.y, ballVelocity.x, ballVelocity.y);
        outScore = score;

        stones.clear();
        stones.reserve(blocks.size());
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
        }
    }

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
    int getScore() const { return score; }
};