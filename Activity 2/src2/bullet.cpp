#include "bullet.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Bullet::Bullet(GameState *game, Buttons *buttons): game(game), buttons(buttons) {};

void Bullet::bulletInputThread() {
    auto shootBullet = [&]
        { game->bullets.push_back({game->shipPos.x + 1, game->shipPos.y + (shipHeight / 2)}); };
    
    while (game->running) {
        /* TODO: Shoot bullet thread
         * If shoot button has been tapped (changed state),
         * add ONE new bullet
         * 
         * 1) Delay / lock / wait?
         * 2) If tapped, add ONE new bullet to game->bullets at ships x,y position
         * 3) Is sync required?
         * 
         * If button is held down, only one shot must be fired!
         */
        
        // vent på at skud-knappen er blevet trykket
        std::unique_lock<std::mutex> lock(game->gameMutex);
        game->shootButton_cv.wait(lock);
        
        // tilføj én ny bullet ved skibets position
        shootBullet();
    }
}

void Bullet::bulletUpdateThread() {
    while (game->running) {
        // Running at fixed speed (bullet movement)
        std::this_thread::sleep_for(std::chrono::milliseconds(25));
        
        /* TODO: Update bullets (move right)
         * 1) Is locking required?
         * 2) For each game->bulles, move them 1 px horisontally
         * 3) Is sync required?
         */
        
        // lås game state mens vi opdaterer bullet positioner
        std::lock_guard<std::mutex> lock(game->gameMutex);
        
        // opdater alle bullets - flyt dem én pixel til højre
        for (auto &b : game->bullets) {
            b.x++;
        }
        
        // signal til andre threads at bullets er opdateret
        game->cv.notify_all();
        
        // Delete bullet when out of screen
        for (auto b = game->bullets.begin(); b != game->bullets.end(); ) {
            if (b->x > displayWidth) {
                b = game->bullets.erase(b);
            } else {
                ++b;
            }
        }
    }
}
