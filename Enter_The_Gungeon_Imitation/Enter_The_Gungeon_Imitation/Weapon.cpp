#include "Weapon.h"
#include "InputManager.h"
#include "Game.h" // ★ 카메라 좌표를 가져오기 위해 필수!
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Weapon::Weapon(const char* texturesheet, SDL_Renderer* ren)
    : GameObject(texturesheet, ren, 0, 0)
{
    // 로봇 시트 우상단에 있는 '손+총' 이미지 좌표 (임시)
    width = 4;
    height = 5;
    srcRect = { 154, 48, width, height };

    angle = 0.0;

    // 회전축(Pivot) 설정: 총의 왼쪽 끝(손잡이)을 기준으로 회전
    pivot.x = 0;
    pivot.y = (height * 4) / 2;
}

void Weapon::UpdatePositionAndAngle(Vector2D playerCenter) {
    // 1. 마우스 좌표 가져오기
    Vector2D mousePos = InputManager::GetInstance()->GetMousePosition();

    // ★ 버그 해결 1: 마우스 좌표를 카메라에 맞게 '월드 좌표'로 변환해 줍니다!
    mousePos.x += Game::camera.x;
    mousePos.y += Game::camera.y;

    // 2. 총의 위치를 플레이어 몸통 중심 언저리로 이동
    position.x = playerCenter.x - 16;
    position.y = playerCenter.y + 10;

    destRect.x = (int)position.x;
    destRect.y = (int)position.y;
    destRect.w = width * 4;
    destRect.h = height * 4;

    // 3. 플레이어와 마우스 사이의 각도 계산
    float dx = mousePos.x - position.x;
    float dy = mousePos.y - position.y;

    angle = atan2(dy, dx) * (180.0 / M_PI);

    // 4. 왼쪽 조준 시 상하 반전
    if (mousePos.x < position.x) {
        flip = SDL_FLIP_VERTICAL;
    }
    else {
        flip = SDL_FLIP_NONE;
    }
}

void Weapon::Render(SDL_Renderer* ren) {
    // ★ 버그 해결 2: 총을 그릴 때도 카메라 위치만큼 빼서(오프셋) 그려야 합니다!
    SDL_Rect renderRect = destRect;
    renderRect.x -= Game::camera.x;
    renderRect.y -= Game::camera.y;

    // destRect가 아니라 보정된 renderRect를 사용합니다!
    SDL_RenderCopyEx(ren, objTexture, &srcRect, &renderRect, angle, &pivot, flip);
}