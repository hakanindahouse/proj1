#include "Game.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

static const float Gravity = 1400.0f;
static const float JumpVelocity = -420.0f;
static const float BirdSpeed = 100.0f;
static const float PipeSpeed = 220.0f;
static const float PipeWidth = 70.0f;
static const float PipeGap = 180.0f;
static const float PipeSpawnInterval = 1.6f;
static const float GroundHeight = 80.0f;

Game::Game()
    : window(nullptr)
    , renderer(nullptr)
    , birdTexture(nullptr)
    , running(false)
    , state(State::Ready)
    , screenWidth(480)
    , screenHeight(640)
    , birdX(0.0f)
    , birdY(0.0f)
    , cameraX(0.0f)
    , birdVelocity(0.0f)
    , birdDirection(1.0f)
    , birdAngle(0.0f)
    , birdRadius(18.0f)
    , score(0)
    , spawnTimer(0.0f) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

Game::~Game() {
    cleanup();
}

bool Game::initSDL() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        SDL_Log("SDL_Init Error: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "Flappy Bird C++",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth,
        screenHeight,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        SDL_Log("SDL_CreateWindow Error: %s", SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer Error: %s", SDL_GetError());
        return false;
    }

    // Create bird texture
    SDL_Surface* birdSurface = SDL_CreateRGBSurface(0, static_cast<int>(birdRadius * 2), static_cast<int>(birdRadius * 2), 32, 0, 0, 0, 0);
    SDL_FillRect(birdSurface, nullptr, SDL_MapRGB(birdSurface->format, 255, 238, 88));
    birdTexture = SDL_CreateTextureFromSurface(renderer, birdSurface);
    SDL_FreeSurface(birdSurface);
    if (!birdTexture) {
        SDL_Log("SDL_CreateTextureFromSurface Error: %s", SDL_GetError());
        return false;
    }

    return true;
}

bool Game::init(const std::string& title, int width, int height) {
    screenWidth = width;
    screenHeight = height;
    birdX = screenWidth * 0.27f;
    birdY = screenHeight * 0.4f;
    cameraX = birdX - screenWidth * 0.27f;
    return initSDL();
}

void Game::reset() {
    birdX = screenWidth * 0.27f;
    birdY = screenHeight * 0.4f;
    cameraX = birdX - screenWidth * 0.27f;
    birdVelocity = 0.0f;
    birdDirection = 1.0f;
    birdAngle = 0.0f;
    score = 0;
    pipes.clear();
    spawnTimer = 0.0f;
    state = State::Ready;
}

void Game::run() {
    running = true;
    reset();

    Uint32 lastTime = SDL_GetTicks();
    while (running) {
        Uint32 current = SDL_GetTicks();
        float deltaTime = (current - lastTime) / 1000.0f;
        lastTime = current;

        processInput();
        update(deltaTime);
        render();

        SDL_Delay(1);
    }
}

void Game::processInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
            return;
        }

        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
                return;
            }
            if (event.key.keysym.sym == SDLK_SPACE) {
                if (state == State::Ready) {
                    state = State::Playing;
                    birdVelocity = JumpVelocity;
                } else if (state == State::Playing) {
                    birdVelocity = JumpVelocity;
                } else if (state == State::GameOver) {
                    reset();
                }
            }
        }

        if (event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_FINGERDOWN) {
            if (state == State::Ready) {
                state = State::Playing;
                birdVelocity = JumpVelocity;
            } else if (state == State::Playing) {
                birdVelocity = JumpVelocity;
            } else if (state == State::GameOver) {
                reset();
            }

            // Set direction based on touch side
            if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (event.button.x < screenWidth / 2) {
                    birdDirection = -1.0f;
                    birdAngle = 180.0f;
                } else {
                    birdDirection = 1.0f;
                    birdAngle = 0.0f;
                }
            } else if (event.type == SDL_FINGERDOWN) {
                if (event.tfinger.x < 0.5f) {
                    birdDirection = -1.0f;
                    birdAngle = 180.0f;
                } else {
                    birdDirection = 1.0f;
                    birdAngle = 0.0f;
                }
            }
        }
    }
}

void Game::spawnPipe() {
    Pipe pipe;
    pipe.x = cameraX + static_cast<float>(screenWidth) + PipeWidth;
    float minGapY = 100.0f;
    float maxGapY = screenHeight - GroundHeight - PipeGap - 80.0f;
    pipe.gapY = minGapY + static_cast<float>(std::rand()) / RAND_MAX * (maxGapY - minGapY);
    pipe.passed = false;
    pipes.push_back(pipe);
}

bool Game::checkCollision() const {
    if (birdY - birdRadius <= 0.0f || birdY + birdRadius >= screenHeight - GroundHeight) {
        return true;
    }

    for (const auto& pipe : pipes) {
        SDL_FRect topRect = { pipe.x, 0.0f, PipeWidth, pipe.gapY };
        SDL_FRect bottomRect = { pipe.x, pipe.gapY + PipeGap, PipeWidth, static_cast<float>(screenHeight) - GroundHeight - (pipe.gapY + PipeGap) };
        SDL_FRect birdRect = { birdX - birdRadius, birdY - birdRadius, birdRadius * 2.0f, birdRadius * 2.0f };

        if (SDL_HasIntersectionF(&topRect, &birdRect) || SDL_HasIntersectionF(&bottomRect, &birdRect)) {
            return true;
        }
    }

    return false;
}

void Game::update(float deltaTime) {
    if (state == State::Playing) {
        birdVelocity += Gravity * deltaTime;
        birdY += birdVelocity * deltaTime;
        birdX += BirdSpeed * deltaTime * birdDirection;
        cameraX = birdX - screenWidth * 0.27f;
        spawnTimer += deltaTime;

        if (spawnTimer >= PipeSpawnInterval) {
            spawnPipe();
            spawnTimer = 0.0f;
        }

        for (auto& pipe : pipes) {
            pipe.x -= PipeSpeed * deltaTime;
            if (!pipe.passed && pipe.x + PipeWidth < birdX) {
                pipe.passed = true;
                score += 1;
            }
        }

        if (checkCollision()) {
            state = State::GameOver;
        }

        if (!pipes.empty() && pipes.front().x + PipeWidth < cameraX) {
            pipes.erase(pipes.begin());
        }
    }
}

static void drawText(SDL_Renderer* renderer, const char* text, int x, int y) {
    // Simple fallback: render basic blocks for digits and letters if needed.
    // On mobile, add SDL_ttf support for richer text if desired.
    (void)renderer;
    (void)text;
    (void)x;
    (void)y;
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 112, 197, 206, 255);
    SDL_RenderClear(renderer);

    // Draw ground
    SDL_Rect groundRect = { 0, screenHeight - static_cast<int>(GroundHeight), screenWidth, static_cast<int>(GroundHeight) };
    SDL_SetRenderDrawColor(renderer, 94, 55, 17, 255);
    SDL_RenderFillRect(renderer, &groundRect);

    // Pipes
    SDL_SetRenderDrawColor(renderer, 86, 163, 54, 255);
    for (const auto& pipe : pipes) {
        SDL_Rect topRect = { static_cast<int>(pipe.x - cameraX), 0, static_cast<int>(PipeWidth), static_cast<int>(pipe.gapY) };
        SDL_Rect bottomRect = { static_cast<int>(pipe.x - cameraX), static_cast<int>(pipe.gapY + PipeGap), static_cast<int>(PipeWidth), screenHeight - static_cast<int>(GroundHeight) - static_cast<int>(pipe.gapY + PipeGap) };
        SDL_RenderFillRect(renderer, &topRect);
        SDL_RenderFillRect(renderer, &bottomRect);
    }

    // Bird
    SDL_Rect birdRect = { static_cast<int>(screenWidth * 0.27f - birdRadius), static_cast<int>(birdY - birdRadius), static_cast<int>(birdRadius * 2), static_cast<int>(birdRadius * 2) };
    SDL_RenderCopyEx(renderer, birdTexture, nullptr, &birdRect, birdAngle, nullptr, SDL_FLIP_NONE);

    // Score and text overlays
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect scoreRect = { 20, 24, 18, 18 };
    SDL_RenderFillRect(renderer, &scoreRect);
    SDL_Rect scoreRect2 = { 48, 24, 18, 18 };
    SDL_RenderFillRect(renderer, &scoreRect2);

    if (state == State::Ready) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 220);
        SDL_Rect hint = { screenWidth / 2 - 140, screenHeight / 2 - 30, 280, 60 };
        SDL_RenderFillRect(renderer, &hint);
    } else if (state == State::GameOver) {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 220);
        SDL_Rect gameOver = { screenWidth / 2 - 160, screenHeight / 2 - 40, 320, 80 };
        SDL_RenderFillRect(renderer, &gameOver);
    }

    SDL_RenderPresent(renderer);
}

void Game::cleanup() {
    if (birdTexture) {
        SDL_DestroyTexture(birdTexture);
        birdTexture = nullptr;
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}
