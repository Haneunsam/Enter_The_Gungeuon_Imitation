#include "Bullet.h"
#include "Define.h"

Bullet::Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir, double dmg)
    : GameObject(texturesheet, ren, x, y), direction(dir), damage(dmg)
{
    speed = 600.0f; // 총알 속도 (플레이어보다 훨씬 빠름)

    // 날아갈 방향 벡터 설정 및 정규화(Normalize)
    velocity = dir;
    velocity.Normalize();
    velocity *= speed;

    dead = false;
    spawnTime = SDL_GetTicks();

    // 총알 이미지 좌표 (시트에서 적당한 노란색 픽셀이나 총알 모양을 찾아 수정해보세요!)
    width = 4;
    height = 4;
    srcRect = { 427, 34, width, height }; // 임시 좌표
}

void Bullet::Update(float deltaTime) {
    GameObject::Update(deltaTime); // 총알 이동

    // 1. 수명 제한 (2초가 지나면 삭제)
    if (SDL_GetTicks() > spawnTime + 2000) {
        dead = true;
    }

    // 2. ★ 추가: 맵 밖으로 날아가면 즉시 삭제 (메모리 절약)
    if (position.x < 0 || position.y < 0 ||
        position.x > ROOM_WIDTH || position.y > ROOM_HEIGHT) {
        dead = true;
    }
}