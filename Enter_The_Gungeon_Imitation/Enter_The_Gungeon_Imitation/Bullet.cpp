#include "Bullet.h"

Bullet::Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir)
    : GameObject(texturesheet, ren, x, y)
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

    // 수명 관리: 태어난 지 2초(2000ms)가 지나면 사망 처리
    if (SDL_GetTicks() > spawnTime + 2000) {
        dead = true;
    }
}