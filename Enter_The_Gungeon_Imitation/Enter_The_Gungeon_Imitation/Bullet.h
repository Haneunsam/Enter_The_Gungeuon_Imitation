#pragma once
#include "GameObject.h"
#include "Vector2D.h"

class Bullet : public GameObject {
public:
    // 생성자: 마지막에 double dmg를 받습니다.
    Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir, double dmg);

    // ★ 수정: 중복된 GetDamage()를 지우고 double 하나만 남깁니다.
    double GetDamage() const { return damage; }

    void Update(float deltaTime) override;

    // 이 총알이 수명이 다했는지 확인하는 함수
    bool IsDead() const { return dead; }

    // 총알을 지우는 함수 (충돌 시 호출)
    void Destroy() { dead = true; }

private:
    Vector2D direction;
    float speed;
    Uint32 spawnTime;
    bool dead;
    double damage; // ★ 이 총알이 가진 데미지 (double)
};