#include "OverheadObstacle.h"

OverheadObstacle::OverheadObstacle(float spawnX, float groundY) : Obstacles(8.f) {
    sf::FloatRect b = obstacles_sprite.getGlobalBounds();

    if (random_obstacle == 0 || random_obstacle == 1) {
        // Spikes / wired-shaped ground obstacle: smaller so the cat clears it easily
        obstacles_sprite.setRotation(sf::degrees(0.f));
        obstacles_sprite.setScale({ 0.45f, 0.45f });
        b = obstacles_sprite.getGlobalBounds();
        // + 14.f compensates for transparent bottom padding so it sits on the grass
        obstacles_sprite.setPosition({ spawnX, groundY - b.size.y + 14.f });
    }
    else if (random_obstacle == 2) {
        // Grass/brick platform: wider to run across, shorter to jump onto
        obstacles_sprite.setRotation(sf::degrees(0.f));
        obstacles_sprite.setScale({ 0.85f, 0.35f });
        b = obstacles_sprite.getGlobalBounds();
        obstacles_sprite.setPosition({ spawnX, groundY - b.size.y });
    }
    else if (random_obstacle == 3) {
        // Red & white striped barrier: remove rotation and keep bottom near the ground
        obstacles_sprite.setRotation(sf::degrees(0.f));
        obstacles_sprite.setScale({ 0.85f, 0.85f });
        b = obstacles_sprite.getGlobalBounds();
        obstacles_sprite.setPosition({ spawnX, groundY - b.size.y + 18.f });
    }
    else {
        obstacles_sprite.setPosition({ spawnX, groundY - b.size.y });
    }
}

sf::FloatRect OverheadObstacle::getBounds() const {
    sf::FloatRect b = obstacles_sprite.getGlobalBounds();

    if (random_obstacle == 0 || random_obstacle == 1) {
        // Tight hitbox around the visible spikes/obstacle
        return sf::FloatRect(
            { b.position.x + b.size.x * 0.14f, b.position.y + b.size.y * 0.22f },
            { b.size.x * 0.72f, b.size.y * 0.65f }
        );
    }



    if (random_obstacle == 3) {
        // Cover only the middle red-and-white bar so you can jump over OR slide under
        return sf::FloatRect(
            { b.position.x + b.size.x * 0.25f, b.position.y + b.size.y * 0.22f },
            { b.size.x * 0.50f, b.size.y * 0.26f }
        );
    }


    return sf::FloatRect(
        { b.position.x + b.size.x * 0.05f, b.position.y + b.size.y * 0.12f },
        { b.size.x * 0.90f, b.size.y * 0.80f }
    );
}

void OverheadObstacle::onCollide(Cat& cat, GameplayStats& stats) {
    if (random_obstacle == 2) {
        // Platform: land on top if falling onto it, otherwise Game Over
        sf::FloatRect b = getBounds();
        sf::FloatRect catRaw = cat.cat_sprite.getGlobalBounds();
        float catBottom = catRaw.position.y + catRaw.size.y;

        if (cat.getVelocityY() >= 0.f && catBottom <= b.position.y + 38.f) {
            cat.landOnPlatform(b.position.y);
        }
        else {
            stats.isGameOver = true;
        }
    }
    else if (random_obstacle == 3) {
        // Safe when sliding beneath it
        if (cat.getState() == CatState::Sliding) {
            return;
        }

        // Safe when jumping cleanly over/onto the top edge
        sf::FloatRect b = getBounds();
        sf::FloatRect catRaw = cat.cat_sprite.getGlobalBounds();
        float catBottom = catRaw.position.y + catRaw.size.y;

        if (cat.getState() == CatState::Jumping && catBottom <= b.position.y + 35.f) {
            return;
        }

        stats.isGameOver = true;
        deactivate();
    }

    else {
        // Spikes / wired / crates: Game Over on hit
        stats.isGameOver = true;
        deactivate();
    }
}
