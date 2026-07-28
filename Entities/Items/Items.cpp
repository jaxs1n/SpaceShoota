//
// Created by jcksn on 7/24/2026.
//

#include "Items.h"


namespace {
    int next_item_entity_id = 0;
}


ItemEntity::ItemEntity(const sf::CircleShape &shape, const sf::Vector2f &spawn_position, const sf::Sprite &sprite, const int item_id) :
    Entity_Id(next_item_entity_id++),
    Item_Id(item_id),
    hitbox(shape),
    position(spawn_position),
    sprite(sprite)
{
    this->sprite.setScale({.3, .3});
    this->sprite.setPosition(spawn_position);
    const sf::FloatRect bounds = this->sprite.getLocalBounds();
    this->sprite.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});

    this->hitbox.setPosition(spawn_position);
    this->hitbox.setOrigin({shape.getRadius(), shape.getRadius()});
}

const sf::Vector2f &ItemEntity::GetPosition() const {
    return position;
}

int ItemEntity::GetItemId() const {
    return Item_Id;
}

int ItemEntity::GetEntityId() const {
    return Entity_Id;
}

float ItemEntity::GetTimeAlive() const {
    return time_alive;
}

const sf::CircleShape &ItemEntity::GetHitbox() const {
    return hitbox;
}

const sf::Sprite &ItemEntity::GetSprite() const {
    return sprite;
}

bool ItemEntity::GetPickupState() const {
    return picked_up;
}

void ItemEntity::Update(const float dt) {
    time_alive += dt;
}

void ItemEntity::Pickup() {
    picked_up = true;
}