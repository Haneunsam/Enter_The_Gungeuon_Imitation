#include "Bullet.h"
#include "Define.h"

Bullet::Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir, double dmg)
    : GameObject(texturesheet, ren, x, y), direction(dir), damage(dmg)
{
    speed = 600.0f;

    // ★ 안전 장치: 방향 벡터가 0이면 정규화 시 에러가 날 수 있으므로 체크
    velocity = dir;
    if (velocity.Length() > 0) {
        velocity.Normalize();
    }
    velocity *= speed;

    dead = false;
    spawnTime = SDL_GetTicks();

    width = 4;
    height = 4;
    srcRect = { 427, 34, width, height };
}

void Bullet::Update(float deltaTime) {
    GameObject::Update(deltaTime);

    if (SDL_GetTicks() > spawnTime + 2000) {
        dead = true;
    }

    // ROOM_WIDTH, ROOM_HEIGHT 경계 체크 (Define.h 기준)
    if (position.x < 0 || position.y < 0 ||
        position.x > ROOM_WIDTH || position.y > ROOM_HEIGHT) {
        dead = true;
    }
}