#include "Entities.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <utility>
#include "steering.h"
#include "SFML/Window/Keyboard.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/Window/Mouse.hpp"

// Reflective Shield Power Up
// Aimbot Power Up
// Super Speed Power Up
// Slow-Mo Power Up
// "Gold Rush" Power Up - More points, enemies become one tap -- maybe every 100 points?
// Juggernaut Enemy Type
// Boss
// Fix aspect ratio -- Resolution scaling & allow full screen
// Homing Missiles
// special attacks? -- RMB/Spacebar cooldown abilities?

namespace {
    int nextBulletId = 0;
}

namespace {
    int nextEnemyId = 0;
}

namespace {
    std::map<int, PlayerItem> id_to_playerItem = {
        {1, PlayerItem::Double_Shot},
        {2, PlayerItem::Cannon_Shot},
        {3, PlayerItem::Super_Speed},
        {4, PlayerItem::Slow_Mo},
        {5, PlayerItem::Missile_Shot}
    };
}

namespace
{
    sf::Texture PlayerBulletTexture{"bullet.png"};
    sf::Texture EnemyBulletTexture{"bullet2.png"};
    sf::Texture CannonBulletTexture{"cannon_ball.png"};

    sf::Texture big_mama_bullet_texture{"bullet2.png"};
    sf::Texture big_mama_cannon_texture{"cannon_ball.png"};

    sf::Sprite CannonBulletSprite{CannonBulletTexture};
    sf::Sprite PlayerBullet{PlayerBulletTexture};
    sf::Sprite EnemyBullet{EnemyBulletTexture};

    void CenterSpriteOrigin(sf::Sprite& sprite)
    {
        const sf::FloatRect bounds = sprite.getLocalBounds();

        sprite.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
    }
}
namespace {
    constexpr float attack_speed_0 = 0.f;
    constexpr float attack_speed_1 = 0.3f;
    constexpr float attack_speed_2 = 0.5f;
    constexpr float attack_speed_3 = 0.63;

    constexpr float armor_0 = 0.f;
    constexpr float armor_1 = 1.f;
    constexpr float armor_2 = 2.f;
    constexpr float armor_3 = 3.f;
}

namespace {
    sf::CircleShape bullet{5, 30};
    sf::CircleShape cannon_ball{15, 30};
}

CharacterEntity::CharacterEntity(sf::CircleShape shape, const int health, const sf::Vector2f position)
    : health{health},
      Id{nextEnemyId++},
      position{position},
      shape{std::move(shape),
      }
{
    this->shape.setOrigin({shape.getRadius(), shape.getRadius()});
    this->shape.setPosition(position);
}

void CharacterEntity::Update(const float dt) {
    velocity += acceleration * dt;
    velocity *= movement_speed;
    SetPosition(position + velocity * dt);
}

void CharacterEntity::SetSpeed(const float speed_) {
    this->movement_speed = speed_;
}

void CharacterEntity::TakeDamage(const int damage) {
    health = health - damage;

}
void CharacterEntity::TakeDamage() {
    this->health--;
}

int CharacterEntity::GetHealth() const {
    return health;
}

int CharacterEntity::GetId() const {
    return Id;
}

sf::Vector2f CharacterEntity::GetPosition() const {
    return position;
}

sf::Vector2f CharacterEntity::GetVelocity() const {
    return velocity;
}

sf::Vector2f CharacterEntity::GetAcceleration() const {
    return acceleration;
}

const sf::CircleShape& CharacterEntity::GetShape() const {
    return shape;
}

sf::CircleShape& CharacterEntity::GetShape() {
    return shape;
}

void CharacterEntity::SetPosition(const sf::Vector2f newPosition) {
    position = newPosition;
    shape.setPosition(position);
}

void CharacterEntity::SetVelocity(const sf::Vector2f newVelocity) {
    velocity = newVelocity;
}

void CharacterEntity::SetAcceleration(const sf::Vector2f newAcceleration) {
    acceleration = newAcceleration;
}

void CharacterEntity::SetHealth(const int health_) {
    this->health = health_;
}

void CharacterEntity::SetHitbox(const float hitbox) {
    shape.setRadius(hitbox);
    shape.setOrigin({hitbox, hitbox});
    shape.setPosition(position);
}

BulletEntity::BulletEntity(sf::CircleShape shape, const sf::Vector2f &starting_pos, const sf::Vector2f &starting_velo, const int damage, const float b_speed, sf::Sprite  sprite) :
Id{nextBulletId++}, damage{damage}, bullet_speed(b_speed), hitbox{std::move(shape)}, position{starting_pos}, velocity(starting_velo), sprite{std::move(sprite)} {
    hitbox.setPosition(position);
    hitbox.setOrigin({shape.getRadius(), shape.getRadius()});
    this->sprite.setScale({.1, .1});

    const sf::FloatRect bounds = this->sprite.getLocalBounds();

    velocity = velocity * bullet_speed;

    this->sprite.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
    this->sprite.setPosition(position);

    const float angle = std::atan2(velocity.y, velocity.x);
    this->sprite.setRotation(sf::radians(angle));
}

void BulletEntity::Update(const float dt) {
    position += velocity * dt;
    hitbox.setPosition(position);
    sprite.setPosition(position);
}

void BulletEntity::SetSpeed(const float speed) {
    velocity = velocity.normalized();
    this->velocity = velocity * speed;
}

const sf::CircleShape& BulletEntity::GetShape() const {
    return hitbox;
}

sf::Vector2f BulletEntity::GetPosition() const {
    return position;
}

const sf::Sprite &BulletEntity::GetSprite() const {
    return sprite;
}

int BulletEntity::GetId() const {
    return Id;
}

Player::Player(sf::Sprite sprite, const sf::Vector2f& starting_pos) :
sprite(std::move(sprite)), entity{sf::CircleShape{40.f, 30},1000000000, sf::Vector2f{starting_pos.x, starting_pos.y}} {
    CenterSpriteOrigin(this->sprite);
    this->sprite.setPosition({starting_pos.x, starting_pos.y});
    health = 1000000000;
}

int Player::GetStartingHealth() const {
    return health;
}

void Player::Update(const float dt, const sf::RenderWindow& window) {
    shoot_cooldown_timer += dt;
    double_shot_cooldown_timer += dt;
    cannon_shot_cooldown_timer += dt;

    sf::Vector2f movementDirection{0.f, 0.f};

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) movementDirection.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) movementDirection.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) movementDirection.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) movementDirection.x += 1.f;

    const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && shoot_cooldown_timer >= attack_speed_1) {
        Shoot(Steering::PlayerDirectionToMouse(mousePosition, entity.GetPosition()));
        for (const auto& item : player_items) {
            if (item == PlayerItem::Double_Shot) {
                allow_double_shot = true;
                double_shot_cooldown_timer = 0.f;
            }
            if (item == PlayerItem::Cannon_Shot && cannon_shot_cooldown_timer >= cannon_shot_allow) {
                ShootCannon(Steering::PlayerDirectionToMouse(mousePosition, entity.GetPosition()));
                cannon_shot_cooldown_timer = 0.f;
            }
            if (item == PlayerItem::Super_Speed) {
                entity.SetSpeed(tally_speed = 600.f);
            }
            if (item == PlayerItem::Missile_Shot) {

            }
        }
        shoot_cooldown_timer = 0.f;
    }
    if (allow_double_shot && double_shot_cooldown_timer >= .05f) {
        Shoot(Steering::PlayerDirectionToMouse(mousePosition, entity.GetPosition()));
        double_shot_cooldown_timer = 0.f;
        allow_double_shot = false;
    }

    sprite.setRotation(sf::degrees(
        Steering::PlayerPointToMouse(mousePosition, entity.GetPosition())
    ));

    const float movementLength = std::sqrt(
        movementDirection.x * movementDirection.x +
        movementDirection.y * movementDirection.y
    );

    if (movementLength > 0.f) {
        movementDirection /= movementLength;
    }

    entity.SetVelocity(movementDirection);
    entity.Update(dt);
    sprite.setPosition(entity.GetPosition());
}

void Player::AddItem(const int item_id) {

    const auto item_it = id_to_playerItem.find(item_id);

    if (item_it == id_to_playerItem.end()) {
        return;
    }

    const PlayerItem& item = item_it->second;

    for (const auto& local_item : player_items) {
        if (local_item == item) {
            switch (item) {
                case PlayerItem::Double_Shot:
                    double_shot_allow -= 0.4f;
                    return;
                case PlayerItem::Cannon_Shot:
                    cannon_shot_allow -= 0.4f;
                    return;
                case PlayerItem::Super_Speed:
                    entity.SetSpeed(tally_speed += 100.f);
                    return;
                default:
                    return;
            }
        }
    }

    player_items.push_back(item);
}

void Player::SetVelocity(const sf::Vector2f velocity) {
    entity.SetVelocity(velocity);
}

void Player::SetAcceleration(const sf::Vector2f acceleration) {
    entity.SetAcceleration(acceleration);
}

void Player::SetPosition(const sf::Vector2f position) {
    entity.SetPosition(position);
}

void Player::TakeDamage() {
    entity.TakeDamage();
}

void Player::Shoot(const sf::Vector2f& closest_enemy_pos) {
    bullets.emplace_back(bullet, entity.GetPosition(), closest_enemy_pos, damage, bullet_speed, PlayerBullet);
}
void Player::ShootCannon(const sf::Vector2f& closest_enemy_pos) {
    bullets.emplace_back(cannon_ball, entity.GetPosition(), closest_enemy_pos, 10, 700, CannonBulletSprite);
}

void Player::RemoveBullet(const int bulletId) {
    std::erase_if(bullets, [bulletId](const BulletEntity &b) {
        return b.GetId() == bulletId;
    });
}

void Player::SetDamage(const int dmg) {
    this->damage += dmg;
}

sf::Vector2f Player::GetPosition() const {
    return entity.GetPosition();
}

const sf::CircleShape& Player::GetShape() const {
    return entity.GetShape();
}

CharacterEntity &Player::GetEntity() {
    return entity;
}

const sf::Sprite& Player::GetSprite() const {
    return sprite;
}

int Player::GetDamage() const {
    return damage;
}

std::list<BulletEntity>& Player::GetBullets() {
    return bullets;
}

std::vector<PlayerItem>& Player::GetPlayerItems() {
    return player_items;
}

Enemy::Enemy(sf::Sprite sprite, const sf::Vector2f& starting_pos, const EnemyType enemy_type) :
    sprite(std::move(sprite)),
    enemy_type(enemy_type),
    entity{sf::CircleShape{50.f, 100},
        0,
        starting_pos}
{
    switch (enemy_type) {
        case EnemyType::Normal:
            entity.SetHealth(5);
            damage = 1;
            entity.SetSpeed(350.f);
            shoot_cooldown = attack_speed_2;
            follow_distance = 100;
            break;

        case EnemyType::Tank:
            entity.SetHealth(10);
            damage = 1;
            entity.SetSpeed(250.f);
            shoot_cooldown = attack_speed_3;
            follow_distance = 100;
            break;

        case EnemyType::Sniper:
            entity.SetHealth(3);
            damage = 3;
            entity.SetSpeed(250.f);
            shoot_cooldown = attack_speed_3;
            follow_distance = 300;
            bullet_speed = 2500.f;
            break;

        case EnemyType::Stealth:
            entity.SetHealth(2);
            damage = 1;
            entity.SetSpeed(400);
            shoot_cooldown = attack_speed_1;
            follow_distance = 50;
            break;

        case EnemyType::Boss_:
            break;
    }
    CenterSpriteOrigin(this->sprite);
    this->sprite.setPosition({starting_pos.x, starting_pos.y});
}

void Enemy::Update(const float dt, const sf::Vector2f& player_pos) {
    shoot_cooldown_timer += dt;
    const sf::Vector2f direction = Steering::EnemyToPlayer(entity.GetPosition(), player_pos);
    Shoot(player_pos);
    if (Steering::StopEnemyMovement(player_pos, entity.GetPosition(), follow_distance)) {
        entity.SetVelocity(direction);
        entity.Update(dt);
        sprite.setPosition({entity.GetPosition().x, entity.GetPosition().y});
    }
}

void Enemy::SetVelocity(const sf::Vector2f velocity) {
    entity.SetVelocity(velocity);
}

void Enemy::SetAcceleration(const sf::Vector2f acceleration) {
    entity.SetAcceleration(acceleration);
}

void Enemy::SetShootCooldown(const float cooldown) {
    this->shoot_cooldown = cooldown;
}

void Enemy::ResetEnemyStatsToDefault() {
    switch (enemy_type) {
        case EnemyType::Normal:
            entity.SetHealth(5);
            damage = 1;
            entity.SetSpeed(350);
            shoot_cooldown = attack_speed_2;
            follow_distance = 100;
            break;

        case EnemyType::Tank:
            entity.SetHealth(10);
            damage = 1;
            entity.SetSpeed(250);
            shoot_cooldown = attack_speed_3;
            follow_distance = 100;
            break;

        case EnemyType::Sniper:
            entity.SetHealth(3);
            damage = 3;
            entity.SetSpeed(250);
            shoot_cooldown = attack_speed_3;
            follow_distance = 300;
            bullet_speed = 2500.f;
            break;

        case EnemyType::Stealth:
            entity.SetHealth(2);
            damage = 1;
            entity.SetSpeed(400);
            shoot_cooldown = attack_speed_1;
            follow_distance = 50;
            break;

        case EnemyType::Boss_:
            break;
    }
}

void Enemy::Shoot(const sf::Vector2f &player_position) {
    const sf::Vector2f direction = Steering::EnemyToPlayer(entity.GetPosition(), player_position);
    if (shoot_cooldown_timer > shoot_cooldown) {
        sf::CircleShape bullet_{5, 30};
        bullets.emplace_back(bullet_, entity.GetPosition(), direction, damage, bullet_speed, EnemyBullet);
        shoot_cooldown_timer = 0.f;
    }
}

void Enemy::PointToPlayer(const sf::Vector2f &player_position) {
    const float theta = Steering::PlayerPointToEnemy(entity.GetPosition(), player_position);
    sprite.setRotation(sf::degrees(theta));
}

sf::Vector2f Enemy::GetPosition() const {
    return entity.GetPosition();
}
const sf::CircleShape &Enemy::GetShape() const {
    return entity.GetShape();
}

const sf::Sprite &Enemy::GetSprite() const {
    return sprite;
}
int Enemy::GetEnemyId() const {
    return entity.GetId();
}

std::list<BulletEntity>& Enemy::GetBullets() {
    return bullets;
}

const std::list<BulletEntity>& Enemy::GetBullets() const {
    return bullets;
}

CharacterEntity& Enemy::GetEntity() {
    return entity;
}

BigMama::BigMama(const sf::Sprite &sprite, const sf::Vector2f &starting_pos) : Enemy(sprite, starting_pos, EnemyType::Boss_) {
    entity.SetHealth(100);
    entity.SetSpeed(350);

    damage = 1;
    follow_distance = 200;
}

void BigMama::UpdatePhase() {
    ++phase;

    switch (phase) { // Kind of a redundant switch, but I added for readability...
        case 1:
            break;
        case 2:
            shoot_cooldown -= .1f;
            follow_distance -= 20;
            cannon_cooldown -= .1f;
            radial_cooldown -= .1f;
            bullet_speed += 500;
            break;
        case 3:
            shoot_cooldown = shoot_cooldown - .1f;
            follow_distance = follow_distance - 20;
            cannon_cooldown = cannon_cooldown - .1f;
            radial_cooldown = radial_cooldown - .1f;
            bullet_speed += 500;
            break;
        default:
            break;
    }
}

namespace {
    sf::CircleShape bullet_{5, 30};
    sf::Sprite big_mama_bullet_sprite{big_mama_bullet_texture};

    sf::CircleShape cannon_{25, 30};
    sf::Sprite big_mama_cannon_sprite{big_mama_cannon_texture};

}

void BigMama::Shoot(const sf::Vector2f &player_position) {
    const sf::Vector2f direction = Steering::EnemyToPlayer(entity.GetPosition(), player_position);
    bullets.emplace_back(bullet_, entity.GetPosition(), direction, 1, bullet_speed, big_mama_bullet_sprite);
}

void BigMama::ShootCannon(const sf::Vector2f &player_position) {
    const sf::Vector2f direction = Steering::EnemyToPlayer(entity.GetPosition(), player_position);
    bullets.emplace_back(cannon_, entity.GetPosition(), direction, 10, bullet_speed - 200, big_mama_cannon_sprite);
}

void BigMama::ShootRadial() { // Hard coding baby
    constexpr sf::Vector2f zero_pi{1, 0};
    constexpr sf::Vector2f pi_fourth{1.414f/2, 1.414f/2};
    constexpr sf::Vector2f pi_half{0, 1};
    constexpr sf::Vector2f three_pi_fourths{-1.414f/2, 1.414f/2};
    constexpr sf::Vector2f pi{-1, 0};
    constexpr sf::Vector2f five_pi_fourths{-1.414f/2, -1.414f/2};
    constexpr sf::Vector2f three_pi_half{0, -1};
    constexpr sf::Vector2f seven_pi_fourths{1.414f/2, -1.414f/2};

    bullets.emplace_back(bullet_, entity.GetPosition(), zero_pi, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), pi_fourth, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), pi_half, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), three_pi_fourths, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), pi, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), five_pi_fourths, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), three_pi_half, 1, bullet_speed, big_mama_bullet_sprite);
    bullets.emplace_back(bullet_, entity.GetPosition(), seven_pi_fourths, 1, bullet_speed, big_mama_bullet_sprite);
}

void BigMama::Update(const float dt, const sf::Vector2f &player_pos) {
    shoot_cooldown_timer += dt;
    cannon_cooldown_timer += dt;
    radial_cooldown_timer += dt;
    dash_cooldown_timer += dt;

    if (entity.GetHealth() <= 66 && phase == 1) {
        UpdatePhase();
    }
    if (entity.GetHealth() <= 33 && phase == 2) {
        UpdatePhase();
    }

    const sf::Vector2f direction = Steering::EnemyToPlayer(entity.GetPosition(), player_pos);

    if (Steering::StopEnemyMovement(player_pos, entity.GetPosition(), follow_distance)) {
        entity.SetVelocity(direction);
        entity.Update(dt);
    }

    else {
        entity.SetVelocity({0.f, 0.f});
    }

    sprite.setPosition(entity.GetPosition());

    if (shoot_cooldown_timer >= shoot_cooldown) {
        Shoot(player_pos);
        shoot_cooldown_timer = 0;
    }
    if (cannon_cooldown_timer >= cannon_cooldown) {
        ShootCannon(player_pos);
        cannon_cooldown_timer = 0;
    }
    if (radial_cooldown_timer >= radial_cooldown) {
        ShootRadial();
        radial_cooldown_timer = 0;
    }
}

Explosion::Explosion(const sf::Sprite &sprite, const sf::Vector2f &starting_pos) : sprite(sprite), position(starting_pos) {
    this->sprite.setPosition(position);
}