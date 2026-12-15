#include "GameObject.h"

GameObject::GameObject() : sprite(texture), active(true) {}

bool GameObject::isActive() const {
    return active;
}

void GameObject::deactivate() {
    active = false;
}