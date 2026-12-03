#ifndef TESTGAME_ENTITIES_H
#define TESTGAME_ENTITIES_H

#include <list>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/System/Vector2.hpp>

#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Sprite.hpp"
#include "Items/Items.h"

// Reflective Shield Power Up
// Aimbot Power Up
// Super Speed Power Up
// Slow-Mo Power Up
// "Gold Rush" Power Up - More points, enemies become one tap -- maybe every 100 points?

enum class EnemyType {
    Normal,
    Tank,
    Stealth,
    Sniper,
    Boss_
};

enum class BossType {
    Boss_Big_Mama,
};

class CharacterEntity {
public:
    CharacterEntity(sf::CircleShape shape, int health, sf::Vector2f position);\

    [[nodiscard]] int GetHealth() const;
    [[nodiscard]] int GetId() const;
    [[nodiscard]] sf::Vector2f GetPosition() const;
    [[nodiscard]] sf::Vector2f GetVelocity() const;
    [[nodiscard]] sf::Vector2f GetAcceleration() const;
    [[nodiscard]] const sf::CircleShape& GetShape() const;
    [[nodiscard]] sf::CircleShape& GetShape();

    void SetPosition(sf::Vector2f position);
    void SetVelocity(sf::Vector2f velocity);
    void SetAcceleration(sf::Vector2f acceleration);
    void SetHealth(int health_);
    void SetSpeed(float speed_);
    void SetHitbox(float hitbox);
    void TakeDamage();
    void Update(float dt);
    void TakeDamage(int damage);

private:
    int health{};
    int Id{};
    float movement_speed{450};
    float shoot_cooldown{.5};

    sf::Vector2f position{};
    sf::Vector2f velocity{};
    sf::Vector2f acceleration{};

    sf::CircleShape shape;
};

class BulletEntity {
public:
    BulletEntity(sf::CircleShape shape, const sf::Vector2f &starting_pos, const sf::Vector2f &starting_velo, int damage, float b_speed, sf::Sprite sprite);

    void Update(float dt);
    void SetSpeed(float speed);

    const sf::CircleShape& GetShape() const;
    const sf::Sprite& GetSprite() const;
    sf::Vector2f GetPosition() const;
    int GetId() const;

private:
    const int Id{};
    int damage{};
    float bullet_speed{};
    sf::CircleShape hitbox;
    sf::Vector2f position{};
    sf::Vector2f velocity{};
    sf::Sprite sprite;
};

class Player {
public:
    explicit Player(sf::Sprite sprite, const sf::Vector2f& starting_pos);

    void Update(float dt, const sf::RenderWindow& window);
    void SetVelocity(sf::Vector2f velocity);
    void SetAcceleration(sf::Vector2f acceleration);
    void SetPosition(sf::Vector2f position);
    void TakeDamage();
    void SetDamage(int dmg);
    void Shoot(const sf::Vector2f& closest_enemy_pos);
    void ShootCannon(const sf::Vector2f& closest_enemy_pos);
    void RemoveBullet(int bulletId);
    void AddItem(int item_id);

    [[nodiscard]] int GetStartingHealth() const;
    [[nodiscard]] sf::Vector2f GetPosition() const;
    [[nodiscard]] const sf::CircleShape& GetShape() const;
    [[nodiscard]] const sf::Sprite& GetSprite() const;
    [[nodiscard]] int GetDamage() const;
    [[nodiscard]] CharacterEntity& GetEntity();
    [[nodiscard]] std::list<BulletEntity>& GetBullets();
    [[nodiscard]] std::vector<PlayerItem>& GetPlayerItems();

private:
    int damage{2};
    int health{};

    float shoot_cooldown_timer{0.f};
    float double_shot_cooldown_timer{0.f};
    float cannon_shot_cooldown_timer{0.f};
    float cannon_shot_allow{.9f};
    float double_shot_allow{.6f};
    float bullet_speed{1400.f};
    float tally_speed{450};

    bool allow_double_shot{false};

    sf::Sprite sprite;
    CharacterEntity entity;
    std::vector<PlayerItem> player_items{};
    std::list<BulletEntity> bullets{};
};

class Enemy {
public:
    virtual ~Enemy() = default;

    Enemy(sf::Sprite sprite, const sf::Vector2f& starting_pos, EnemyType enemy_type);

    virtual void Update(float dt, const sf::Vector2f& player_pos);
    void SetVelocity(sf::Vector2f velocity);
    void SetAcceleration(sf::Vector2f acceleration);
    virtual void Shoot(const sf::Vector2f& player_position);
    void PointToPlayer(const sf::Vector2f& player_position);
    void SetShootCooldown(float cooldown);
    virtual void ResetEnemyStatsToDefault();

    [[nodiscard]] sf::Vector2f GetPosition() const;
    [[nodiscard]] const sf::CircleShape& GetShape() const;
    [[nodiscard]] const sf::Sprite& GetSprite() const;
    [[nodiscard]] CharacterEntity& GetEntity();
    [[nodiscard]] std::list<BulletEntity>& GetBullets();
    [[nodiscard]] const std::list<BulletEntity>& GetBullets() const;

    int GetEnemyId() const;

protected:
    int follow_distance{50};
    int damage{1};

    float bullet_speed{1400.f};
    float shoot_cooldown{0.5f};
    float shoot_cooldown_timer{0};

    sf::Sprite sprite;
    EnemyType enemy_type{EnemyType::Normal};
    CharacterEntity entity;
    std::list<BulletEntity> bullets{};
};

class BigMama : public Enemy {
public:
    BigMama(const sf::Sprite &sprite, const sf::Vector2f& starting_pos);

    void Update(float dt, const sf::Vector2f& player_pos) override;
    void UpdatePhase();

private:
    void Shoot(const sf::Vector2f &player_position) override;

    void ShootCannon(const sf::Vector2f &player_position);
    void ShootRadial();

    int phase{1};

    const BossType boss_type{BossType::Boss_Big_Mama};

    float dash_cooldown{1.5f};
    float dash_cooldown_timer{0.f};
    float cannon_cooldown{.7f};
    float cannon_cooldown_timer{0.f};
    float radial_cooldown{.5f};
    float radial_cooldown_timer{0.f};
};

struct Explosion {
    float lifetime{.25};

    sf::Sprite sprite;
    sf::Vector2f position;

    Explosion(const sf::Sprite &sprite, const sf::Vector2f& starting_pos);
};

#endif