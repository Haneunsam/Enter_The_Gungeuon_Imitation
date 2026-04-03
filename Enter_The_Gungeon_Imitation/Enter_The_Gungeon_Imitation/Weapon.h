#pragma once
#include "GameObject.h"
#include "Vector2D.h"

class Weapon : public GameObject {
public:
    Weapon(const char* texturesheet, SDL_Renderer* ren);

    // 총은 독자적으로 움직이는 게 아니라 플레이어 손에 붙어있어야 합니다.
    void UpdatePositionAndAngle(Vector2D holderCenter, Vector2D targetPos);
    
    double GetDamage() const { return damage; }

    // 부모의 Render를 무시하고, '회전'이 들어간 독자적인 렌더링을 합니다.
    void Render(SDL_Renderer* ren) override;

private:
    double damage = 5.0; // 기본 데미지 5.0
    double angle;       // 회전 각도 (SDL은 double형 각도를 사용합니다)
    SDL_Point pivot;    // 회전의 중심축 (총의 손잡이 부분)

};