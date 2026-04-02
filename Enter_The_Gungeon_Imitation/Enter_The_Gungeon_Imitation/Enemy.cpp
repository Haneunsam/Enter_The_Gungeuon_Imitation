#include "Enemy.h"
#include "Define.h"
#include <vector>
#include <cmath>

// 파란색 배경 투명 처리 (RGB: 0, 162, 232 로 임시 세팅. 시트와 다르면 수정하세요)
Enemy::Enemy(const char* texturesheet, SDL_Renderer* ren, float x, float y)
    : GameObject(texturesheet, ren, x, y, 0, 152, 239)
{
    speed = ENEMY_SPEED;
    hp = 3;

    // ★ 추가: 사격 변수 초기화 (1초 = 1000ms마다 한 발씩 쏨)
    pRenderer = ren;
    lastFireTime = 0;
    fireRate = ENEMY_FIRE_RATE;

    currentFrame = 0;
    frameTimer = SDL_GetTicks();
    isMoving = false;
    currentFacing = Facing::DOWN; // 기본 방향

    width = 14;
    height = 25;

    // -------------------------------------------------------------
    // [1. 옆면 (SIDE) 애니메이션] - 유저님 작성 코드 완벽 보존!
    // -------------------------------------------------------------
    int idleStartY = 15;
    int idleSideStartX = 5;
    int idleGap = 15;
    for (int i = 0; i < 2; ++i) {
        idleSideFrames.push_back({ idleSideStartX + (i * idleGap), idleStartY, width, height });
    }

    std::vector<std::vector<int>> walkSide = {
        {5, 52, 13, 24}, {20, 52, 19, 24}, {38, 52, 19, 24},
        {56, 52, 16, 24}, {71, 52, 19, 24}, {89, 52, 20, 24}
    };
    for (int i = 0; i < 6; ++i) {
        walkSideFrames.push_back({ walkSide[i][0], walkSide[i][1], walkSide[i][2], walkSide[i][3] });
    }

    // -------------------------------------------------------------
    // [2. 정면 (DOWN) 애니메이션 양식]
    // -------------------------------------------------------------
    // TODO: 아래를 바라보는 대기 모션 좌표 채우기
    for (int i = 0; i < 2; ++i) {
        idleDownFrames.push_back({ 39 + (i * idleGap), idleStartY, width, height});
    }
    // TODO: 아래를 바라보는 걷기 모션 좌표 채우기
    int wakeDownY = 79;
    std::vector<std::vector<int>> walkDown = {
        {5, wakeDownY, 13, 24}, {22, wakeDownY, 19, 24}, {42, wakeDownY, 19, 24},
        {62, wakeDownY, 16, 24}, {79, wakeDownY, 19, 24}, {99, wakeDownY, 20, 24}
    };
    for (int i = 0; i < walkDown.size(); ++i) {
        walkDownFrames.push_back({ walkDown[i][0], walkDown[i][1], walkDown[i][2], walkDown[i][3] });
    }

    // -------------------------------------------------------------
    // [3. 뒷면 (UP) 애니메이션 양식]
    // -------------------------------------------------------------
    int idleUpStartY = 0; // 임시 좌표
    for (int i = 0; i < 2; ++i) {
        idleUpFrames.push_back({ 73 + (i * idleGap), idleStartY, width, height });
    }
    int wakeUpY = 106;
    std::vector<std::vector<int>> walkUp = {
        {5, wakeUpY, 13, 24}, {18, wakeUpY, 19, 24}, {36, wakeUpY, 19, 24},
        {56, wakeUpY, 14, 24}, {71, wakeUpY, 19, 24}, {89, wakeUpY, 16, 24},
        /*{107, wakeUpY, 15, 24}, *//*{133, wakeUpY, 16, 24}, {148, wakeUpY, 19, 24},
        {167, wakeUpY, 16, 24}, {185, wakeUpY, 19, 24}*/
    };
    for (int i = 0; i < walkUp.size(); ++i) {
        walkUpFrames.push_back({ walkUp[i][0], walkUp[i][1], walkUp[i][2], walkUp[i][3] });
    }

    // 시작 애니메이션 지정
    currentAnim = &idleSideFrames;
    srcRect = (*currentAnim)[0];
}

Enemy::~Enemy() {
    // ★ 추가: 적이 죽을 때 날아가던 총알도 메모리에서 청소
    for (auto b : bullets) {
        delete b;
    }
    bullets.clear();
}

void Enemy::Update(float deltaTime, Vector2D playerPos) {
    Vector2D centerPos(position.x + (width * GLOBAL_SCALE) / 2, position.y + (height * GLOBAL_SCALE) / 2);
    Vector2D chaseDir = playerPos - centerPos;
    float distance = sqrt((chaseDir.x * chaseDir.x) + (chaseDir.y * chaseDir.y));

    isMoving = false;
    velocity.x = 0; velocity.y = 0;

    if (distance > ENEMY_STOP_DISTANCE) {
        isMoving = true;
        chaseDir.Normalize();
        velocity = chaseDir * speed;
    }
    else if (distance < ENEMY_RETREAT_DISTANCE) {
        isMoving = true;
        chaseDir.Normalize();
        velocity = chaseDir * (-speed * 0.4f);
    }
    else {
        chaseDir.Normalize();
    }

    // 방향(Angle) 계산 및 애니메이션 전환 (기존 코드 그대로!)
    double angle = atan2(chaseDir.y, chaseDir.x) * (180.0 / M_PI);

    if (angle >= -45.0 && angle < 45.0) {
        currentFacing = Facing::SIDE;
        flip = SDL_FLIP_HORIZONTAL;
    }
    else if (angle >= 45.0 && angle < 135.0) {
        currentFacing = Facing::DOWN;
        flip = SDL_FLIP_NONE;
    }
    else if (angle >= 135.0 || angle < -135.0) {
        currentFacing = Facing::SIDE;
        flip = SDL_FLIP_NONE;
    }
    else if (angle >= -135.0 && angle < -45.0) {
        currentFacing = Facing::UP;
        flip = SDL_FLIP_NONE;
    }

    // -------------------------------------------------------------
    // ★ 적의 사격 로직 및 총알 업데이트
    // -------------------------------------------------------------
    // 사거리 안에 있고 쿨타임이 찼다면 발사!
    if (distance < ENEMY_ATTACK_RANGE) {
        if (SDL_GetTicks() > lastFireTime + fireRate) {
            // 적의 총알 생성 (플레이어 총알 이미지를 임시로 사용)
            Bullet* newBullet = new Bullet("The Robot.png", pRenderer, centerPos.x, centerPos.y, chaseDir);
            bullets.push_back(newBullet);
            lastFireTime = SDL_GetTicks();
        }
    }

    // 발사된 총알 이동 및 수명 관리
    for (auto it = bullets.begin(); it != bullets.end(); ) {
        (*it)->Update(deltaTime);
        if ((*it)->IsDead()) {
            delete* it;
            it = bullets.erase(it);
        }
        else {
            ++it;
        }
    }
    // ★ 상태에 따른 애니메이션 결정 ★
    std::vector<SDL_Rect>* targetAnim = &idleDownFrames;

    switch (currentFacing) {
    case Facing::DOWN: targetAnim = isMoving ? &walkDownFrames : &idleDownFrames; break;
    case Facing::UP:   targetAnim = isMoving ? &walkUpFrames : &idleUpFrames; break;
    case Facing::SIDE: targetAnim = isMoving ? &walkSideFrames : &idleSideFrames; break;
    }

    // 애니메이션이 바뀌면 프레임 초기화
    if (currentAnim != targetAnim) {
        currentAnim = targetAnim;
        currentFrame = 0;
    }

    int animDelay = isMoving ? 120 : 450;

    if (currentAnim->size() > 0 && SDL_GetTicks() > frameTimer + animDelay) {
        currentFrame = (currentFrame + 1) % currentAnim->size();
        srcRect = (*currentAnim)[currentFrame];
        frameTimer = SDL_GetTicks();
    }

    GameObject::Update(deltaTime);
}

void Enemy::Render(SDL_Renderer* ren) {
    GameObject::Render(ren); // 1. 자기 몸통 그리기

    // 2. 자기가 쏜 총알들 그리기
    for (auto b : bullets) {
        b->Render(ren);
    }
}
