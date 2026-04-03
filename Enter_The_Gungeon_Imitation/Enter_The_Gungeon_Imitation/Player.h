#pragma once
#include "GameObject.h"
#include "Weapon.h"
#include "Bullet.h"
#include <vector>

class Player : public GameObject {
public:
    Player(const char* texturesheet, SDL_Renderer* ren, float x, float y);
    ~Player();

    void Update(float deltaTime) override;
    Vector2D CalculateWorldCenter() const;
    void Render(SDL_Renderer* ren) override;
    std::vector<Bullet*>& GetBullets() { return bullets; }
    bool IsRolling() const { return isRolling; }
    void TakeDamage(int damage);
    int GetHP() const { return hp; }

    double GetTotalDamage() {
        double baseDamage = 0.0;
        double gunDamage = equippedGun ? equippedGun->GetDamage() : 0.0;
        return baseDamage + gunDamage;
    }


private:
    // 무기 및 총알
    Weapon* equippedGun;
    SDL_Renderer* pRenderer;
    std::vector<Bullet*> bullets;
    Uint32 lastFireTime;
    int fireRate;

    // 구르기(Dodge Roll) 전용 변수들
    bool isRolling;
    bool isInvincible;
    float rollDistance;
    float rollSpeed;
    Uint32 rollStartTime;
    int rollDuration;
    Vector2D rollDirection;

    int hp;
    bool isHit;            // 피격 후 무적 깜빡임 상태인가?
    Uint32 hitStartTime;   // 피격 당한 시간

    // 구르기 전용 애니메이션 (걷기/대기는 부모가 관리하므로 구르기만 남김!)
    std::vector<SDL_Rect> rollDownFrames, rollUpFrames, rollSideFrames, rollSideBackFrames;
};