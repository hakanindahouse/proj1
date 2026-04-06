#pragma once

#include <SDL.h>
#include <vector>
#include <string>

class Game {
public:
    Game();
    ~Game();

    bool init(const std::string& title, int width, int height);
    void run();

private:
    enum class State {
        Ready,
        Playing,
        GameOver
    };

    struct Pipe {
        float x;
        float gapY;
        bool passed;
    };

    bool initSDL();
    void reset();
    void processInput();
    void update(float deltaTime);
    void render();
    void cleanup();
    void spawnPipe();
    bool checkCollision() const;

    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* birdTexture;
    bool running;
    State state;

    int screenWidth;
    int screenHeight;
    float birdX;
    float birdY;
    float cameraX;
    float birdVelocity;
    float birdDirection;
    float birdAngle;
    float birdRadius;
    int score;
    float spawnTimer;
    std::vector<Pipe> pipes;
};
