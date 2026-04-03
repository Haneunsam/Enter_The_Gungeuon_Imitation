#include "Weapon.h"
#include "InputManager.h"
#include "Game.h" // ★ 카메라 좌표를 가져오기 위해 필수!
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Weapon::Weapon(const char* texturesheet, SDL_Renderer* ren)
    : GameObject(texturesheet, ren, 0, 0) {
    width = 4; height = 5;
    srcRect = { 154, 48, width, height };
    angle = 0.0;
    pivot.x = 0; pivot.y = (height * 4) / 2;
}

void Weapon::UpdatePositionAndAngle(Vector2D holderCenter, Vector2D targetPos) {
    // 1. 총의 위치를 쥐고 있는 캐릭터 몸통 중심 언저리로 이동
    position.x = holderCenter.x - 16;
    position.y = holderCenter.y + 10;

    destRect.x = (int)position.x;
    destRect.y = (int)position.y;
    destRect.w = width * 4;
    destRect.h = height * 4;

    // 2. 캐릭터와 타겟(마우스 or 플레이어) 사이의 각도 계산
    float dx = targetPos.x - position.x;
    float dy = targetPos.y - position.y;

    angle = atan2(dy, dx) * (180.0 / M_PI);

    // 3. 타겟이 왼쪽에 있으면 총 상하 반전
    if (targetPos.x < position.x) {
        flip = SDL_FLIP_VERTICAL;
    }
    else {
        flip = SDL_FLIP_NONE;
    }
}

void Weapon::Render(SDL_Renderer* ren) {
    SDL_Rect renderRect = destRect;
    renderRect.x -= Game::camera.x;
    renderRect.y -= Game::camera.y;
    SDL_RenderCopyEx(ren, objTexture, &srcRect, &renderRect, angle, &pivot, flip);
}