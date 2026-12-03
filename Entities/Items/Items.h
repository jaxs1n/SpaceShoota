//
// Created by jcksn on 7/24/2026.
//

#ifndef TESTGAME_ITEMS_H
#define TESTGAME_ITEMS_H

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Sprite.hpp"

enum class BulletType {
    Poison_Bullet,
    Impact_Bullet,
    Ice_Bullet,
    Penetration_Bullet,
    Missile_Bullet,
};

enum class PlayerItem {
    Triple_Shot,
    Double_Shot,
    Cannon_Shot,
    Reflective_Shield,
    Aimbot,
    Super_Speed,
    Slow_Mo,
    Missile_Shot
};

class BulletItem {
    public:
    BulletItem(BulletType bullet_type, sf::Sprite sprite);
private:
    BulletType bullet_type{};
    float time_alive{};
    sf::Sprite sprite;
};

class ItemEntity {
public:
    ItemEntity(const sf::CircleShape &shape, const sf::Vector2f &spawn_position, const sf::Sprite &sprite, int item_id);

    void Update(float dt);
    void Pickup();

    [[nodiscard]] int GetEntityId() const;
    [[nodiscard]] int GetItemId() const;
    [[nodiscard]] float GetTimeAlive() const;
    [[nodiscard]] const sf::CircleShape& GetHitbox() const;
    [[nodiscard]] const sf::Vector2f& GetPosition() const;
    [[nodiscard]] const sf::Sprite& GetSprite() const;
    [[nodiscard]] bool GetPickupState() const;

private:
    int Entity_Id;
    int Item_Id;

    float time_alive{0.f};

    bool picked_up{false};

    sf::CircleShape hitbox;
    sf::Vector2f position{};
    sf::Sprite sprite;
};


#endif //TESTGAME_ITEMS_H