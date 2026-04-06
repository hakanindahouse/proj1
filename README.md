# proj1

A minimal Flappy Bird-style game written in C++ using SDL2.

## Build

### Desktop (Linux / macOS)

1. Install SDL2 development libraries.
2. Create a build directory:
   ```bash
   mkdir -p build && cd build
   cmake ..
   cmake --build .
   ```
3. Run the game:
   ```bash
   ./FlappyBirdCPP
   ```

## Mobile Targets

This project is written in portable C++ and can be used as game logic for Android and iOS builds.

### Android

- Use SDL2 for Android and the NDK.
- Add `src/main.cpp`, `src/Game.cpp`, and `src/Game.h` to your Android SDL2 project.
- Build with the Android NDK toolchain and package as an APK.

### iOS

- Use SDL2 for iOS with an Xcode project.
- Add the same C++ sources to the Xcode target.
- Configure `SDL2.framework` or the SDL2 iOS library.

> The game logic is platform-independent; the SDL2 layer provides the mobile integration.
