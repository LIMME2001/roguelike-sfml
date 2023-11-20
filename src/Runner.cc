#include "Runner.h"
#include "TextureManager.h"


Runner::Runner(/*parametrar*/) {
    //till en början random koord, ev funktion för att spawna baserat på player
    x_pos = 50; 
    y_pos = 50;
    
    //new texture later...
    sprite.setTexture(TextureManager::load("resources/images/player.png"));
    sprite.setScale(0.1, 0.1);
    sf::FloatRect rect = sprite.getLocalBounds();
    sprite.setOrigin(rect.width/2, rect.height/2);
    sprite.setPosition(x_pos, y_pos);


    
    //implementation av konstruktorn
}

void Runner::attack_player(/*parametrar*/) {

    //implementation av attack funktionen
}

void Runner::decreaseHP(/*parametrar*/) {

    //implementation för att minska spelarens HP
}

void Runner::move_to_player(/*parametrar*/) {

    //implementation av rörelsefunktionen
}

bool Runner::check_dead(/*parametrar*/) {

    //implementation för att kika om fienden är död
    //return 'true' om HP är 0
}

void Runner::createXP(/*parametrar*/) {

    //implementation för att skapa XP-instan
}