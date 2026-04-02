#pragma once
#include "GameObject.h"
#include "Bullet.h" // ★ 총알 클래스 포함
#include <vector>

class Enemy : public GameObject {
public:
    Enemy(const char* texturesheet, SDL_Renderer* ren, float x, float y);
    ~Enemy();

    void Update(float deltaTime, Vector2D playerPos);
    void Render(SDL_Renderer* ren) override; // ★ 적의 총알을 그리기 위해 추가

    bool IsDead() const { return hp <= 0; }
    void TakeDamage(int damage) { hp -= damage; }

    // ★ Game.cpp에서 적의 총알과 플레이어의 충돌을 검사할 때 꺼내 쓸 탄창
    std::vector<Bullet*>& GetBullets() { return bullets; }

private:
    int hp;

    // -------------------------------------------------------------
    // ★ 추가된 사격 관련 변수들
    // -------------------------------------------------------------
    SDL_Renderer* pRenderer;
    std::vector<Bullet*> bullets; // 적의 탄창
    Uint32 lastFireTime;
    int fireRate;                 // 적의 사격 쿨타임
};