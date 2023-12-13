# Banger spel

A small roguelike game for project in TDDC76. Made in c++ using SFML.

<img style="display: block; margin: 0 auto" width="460" height="300" src="resources/images/Bangerpreview.png">


## Description

Avoid getting hit by enemies by using WASD. Shoot projectiles to kill enemies using left mouse button. Finally collect XP and survive long enough to climb the leaderboard!

## Getting Started

### Dependencies

SFML is needed for compilation and running of the game. Run the following in the terminal to download SFML.
```
sudo apt-get install libsfml-dev
```

### Installing and executing program

Clone the project, cd to directory, make, run game.
```
git clone git@gitlab.liu.se:TDDC76-2023-PRA1/Isak-3.git
cd Isak-3
make
./play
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
https://www.sfml-dev.org/documentation/2.6.1/	(SFML documentation)\
https://www.ida.liu.se/~TDDC76/					(TDDC76 kurshemsida)

### Sprites
https://opengameart.org/content/scifi-creature-tileset-mini-32x32-scifi-creature-icons - Runner sprite\
https://opengameart.org/content/heart-pixel-art - heart sprite\
https://opengameart.org/content/xeon-ultimate-smash-friends - player sprite\
https://opengameart.org/content/asteroid-1 - obstacle sprite\
https://opengameart.org/content/astrominer-sprites - shooter sprite\
https://opengameart.org/content/assets-free-laser-bullets-pack-2020 - projectile sprite\
https://opengameart.org/content/explosion-set-1-m484-games - explosion sprite\
https://opengameart.org/content/blood-splat-animations - blood sprite\


### Sounds
https://www.youtube.com/watch?v=Xa90OVJkBos (Game music)\
https://www.youtube.com/watch?v=SVMHv7HfG1Q (Game over)\
https://www.youtube.com/watch?v=lGNwnstqAO4 (Gunshot)\
https://www.youtube.com/watch?v=wAxM_vvR2Jo (XP)\
https://www.youtube.com/watch?v=xYJ63OTMDL4 (oof)
