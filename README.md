# Banger spel

A small indie roguelike game for project in TDDC76. Made in c++ using SFML.

## Description

Avoid getting hit by enemies by using WASD. Shoot projectiles to kill enemies using left click. Finally collect XP and climb the leaderboard!

## Getting Started

### Dependencies

SFML is needed for compilation and running of the game. Run the following in the terminal to download SFML.
```
sudo apt-get install libsfml-dev
```

### Installing and executing program

Clone the project, cd to directory, run make, run game.
```
git@gitlab.liu.se:TDDC76-2023-PRA1/Isak-3.git
cd Isak-3
make
./game
```

## Clean directory

Running make creates object files. Run the following command to delete them.
```
make clean
```
To also delete the executable run
```
make zap
```

## Credits

### Code snippets, inspiration and documentation
https://www.sfml-dev.org/documentation/2.6.1/	(SFML documentation)
https://www.ida.liu.se/~TDDC76/					(TDDC76 kurshemsida)

### Sprites
https://opengameart.org/content/scifi-creature-tileset-mini-32x32-scifi-creature-icons  (runner1.png)
https://opengameart.org/content/heart-pixel-art             (heart1.png)
https://opengameart.org/content/xeon-ultimate-smash-friends (playertextures.png)
https://opengameart.org/content/asteroid-1                  (obstacle1.png)
https://opengameart.org/content/set-faction9-spaceships     (shooter1.png)
https://opengameart.org/content/alien-spaceship-sprite-pack (shooter2.png)
https://opengameart.org/content/astrominer-sprites          (shooter3.png)
https://opengameart.org/content/assets-free-laser-bullets-pack-2020 (Projectiles)
https://opengameart.org/content/explosion-set-1-m484-games (Explosion)
https://opengameart.org/content/blood-splat-animations (Bloodsplatter)


### Sounds
https://www.youtube.com/watch?v=Xa90OVJkBos (Game music)
https://www.youtube.com/watch?v=SVMHv7HfG1Q (Game over)
https://www.youtube.com/watch?v=lGNwnstqAO4 (Gunshot)
https://www.youtube.com/watch?v=wAxM_vvR2Jo (XP)
https://www.youtube.com/watch?v=xYJ63OTMDL4 (oof)