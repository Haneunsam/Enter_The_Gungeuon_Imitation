#pragma once
#include "GameObject.h"
#include "Vector2D.h"

class Bullet : public GameObject {
public:
    // ★ 수정: 매개변수 맨 끝에 데미지(dmg)를 추가로 받습니다.
    Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir, double dmg);
    double GetDamage() const { return damage; }

    void Update(float deltaTime) override;

    // 이 총알이 수명이 다했는지 확인하는 함수
    bool IsDead() const { return dead; }
   
    int GetDamage() const { return damage; } // ★ 밖에서 데미지를 확인할 수 있는 함수

    // 총알을 지우는 함수
    void Destroy() { dead = true; }
private:
    Vector2D direction;
    float speed;
    Uint32 spawnTime;
    bool dead;
    double damage;// ★ 이 총알이 가진 데미지
};