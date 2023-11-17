# Axel Thunells test branch

I (Axel) use this branch to test sfml and cpp features.

## How To Run

The following example compiles all programs and run one of them.
```cpp
make
./move
```
To clear the repository of both object files and executables run:
```cpp
make zap
```

## Programs and Description
* drawtime: Draws on screen time seconds since start. Uses sf::Text and sf::Clock. 
* move: Move circle with arrow keys. Uses sf::CircleShape, std::rand and sf::Keyboard.
* omegatroll: Fun surprise when you try to close the window.


