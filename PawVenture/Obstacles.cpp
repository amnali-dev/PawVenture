#include "Obstacles.h"

Obstacles::Obstacles(float padding)
    : GameObject(),
    obstacles_sprite(obstacles_texture),
    obstacle_speed(450),
    random_obstacle(0),
    hitboxPadding(padding)
{
    obstacles_texture.loadFromFile("CatRunner_Assets/Images/Obstacles/obstacles_sheet.png");

    random_obstacle = rand() % 4;
    if (random_obstacle == 0) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 356, 196 }));
        obstacles_sprite.setScale({ 0.6f, 0.6f });
        obstacles_sprite.setPosition({ 1280.f, 408.f });
    }
    else if (random_obstacle == 1) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 0 }, { 356, 196 }));
        obstacles_sprite.setScale({ 0.5f, 0.5f });
        obstacles_sprite.setPosition({ 1280.f, 431.f });
    }
    else if (random_obstacle == 2) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 196 }, { 356, 196 }));
        obstacles_sprite.setScale({ 0.9f, 0.6f });
        obstacles_sprite.setPosition({ 1280.f, 408.f });
    }
    else if (random_obstacle == 3) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 196 }, { 356, 196 }));
        obstacles_sprite.setRotation(sf::degrees(5.f));
        obstacles_sprite.setScale({ 0.99f, 0.99f });
        obstacles_sprite.setPosition({ 1280.f, 333.f });
    }
}

void Obstacles::moveLeft(sf::Time& dt)
{
    obstacles_sprite.move({ -obstacle_speed * dt.asSeconds(), 0.f });
}

Obstacles::Obstacles(const Obstacles& ob)
    : GameObject(),
    obstacles_texture(ob.obstacles_texture),
    obstacles_sprite(obstacles_texture),
    obstacle_speed(ob.obstacle_speed),
    random_obstacle(ob.random_obstacle),
    hitboxPadding(ob.hitboxPadding)
{
    obstacles_sprite.setTexture(obstacles_texture, true);
    if (random_obstacle == 0) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 356, 196 }));
    }
    else if (random_obstacle == 1) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 0 }, { 356, 196 }));
    }
    else if (random_obstacle == 2) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 196 }, { 356, 196 }));
    }
    else if (random_obstacle == 3) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 196 }, { 356, 196 }));
    }
    obstacles_sprite.setScale(ob.obstacles_sprite.getScale());
    obstacles_sprite.setPosition(ob.obstacles_sprite.getPosition());
    obstacles_sprite.setRotation(ob.obstacles_sprite.getRotation());
}

Obstacles& Obstacles::operator=(const Obstacles& obst)
{
    if (this == &obst) {
        return *this;
    }
    obstacles_texture = obst.obstacles_texture;
    obstacles_sprite.setTexture(obstacles_texture, true);
    random_obstacle = obst.random_obstacle;
    obstacle_speed = obst.obstacle_speed;
    hitboxPadding = obst.hitboxPadding;

    if (random_obstacle == 0) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 356, 196 }));
    }
    else if (random_obstacle == 1) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 0 }, { 356, 196 }));
    }
    else if (random_obstacle == 2) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 0, 196 }, { 356, 196 }));
    }
    else if (random_obstacle == 3) {
        obstacles_sprite.setTextureRect(sf::IntRect({ 356, 196 }, { 356, 196 }));
    }
    obstacles_sprite.setScale(obst.obstacles_sprite.getScale());
    obstacles_sprite.setPosition(obst.obstacles_sprite.getPosition());
    obstacles_sprite.setRotation(obst.obstacles_sprite.getRotation());
    return *this;
}

bool Obstacles::isPlatform()
{
    return random_obstacle == 2;
}

// --- Functions moved from Obstacle.cpp ---

void Obstacles::update(float dt, float currentSpeed)
{
    obstacles_sprite.move({ -currentSpeed * dt, 0.f });

    sf::FloatRect bounds = obstacles_sprite.getGlobalBounds();
    if (bounds.position.x + bounds.size.x < 0.f) {
        deactivate();
    }
}

void Obstacles::render(sf::RenderWindow& window)
{
    if (active) {
        window.draw(obstacles_sprite);
    }
}

sf::FloatRect Obstacles::getBounds() const
{
    sf::FloatRect bounds = obstacles_sprite.getGlobalBounds();
    return sf::FloatRect(
        { bounds.position.x + hitboxPadding, bounds.position.y + hitboxPadding },
        { bounds.size.x - 2.f * hitboxPadding, bounds.size.y - 2.f * hitboxPadding }
    );
}

void Obstacles::onCollide(Cat& cat, GameplayStats& stats)
{
    (void)cat;
    stats.isGameOver = true;
    deactivate();
}