#pragma once
#include "GameObject.h"
#include "Vector2D.h"

class Bullet : public GameObject {
public:
    // 생성할 때 날아갈 '방향(dir)'을 추가로 받습니다.
    Bullet(const char* texturesheet, SDL_Renderer* ren, float x, float y, Vector2D dir);

    void Update(float deltaTime) override;

    // 이 총알이 수명이 다했는지 확인하는 함수
    bool IsDead() const { return dead; }
   
    // 총알을 지우는 함수
    void Destroy() { dead = true; }
private:
    float speed;
    bool dead;          // 사망(삭제) 여부
    Uint32 spawnTime;   // 총알이 태어난 시간
};