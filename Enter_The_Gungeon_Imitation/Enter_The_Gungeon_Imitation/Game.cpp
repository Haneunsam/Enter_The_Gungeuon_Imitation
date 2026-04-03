#include "Define.h"
#include "Game.h"
#include "InputManager.h"
#include <iostream>
#include "Enemy.h"

SDL_Rect Game::camera = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };

Game::Game() : isRunning(false), window(nullptr), renderer(nullptr), player(nullptr), enemy(nullptr), lastTime(0) {}
Game::~Game() {}

void Game::init(const char* title, int xpos, int ypos, int width, int height, bool fullscreen) {
    int flags = fullscreen ? SDL_WINDOW_FULLSCREEN : 0;

    if (SDL_Init(SDL_INIT_VIDEO) == 0) {
        window = SDL_CreateWindow(title, xpos, ypos, width, height, flags);
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (renderer) {
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
            isRunning = true;
        }
    }
    else {
        isRunning = false; return;
    }
    IMG_Init(IMG_INIT_PNG);

    player = new Player("The Robot.png", renderer, 350.0f, 250.0f);
    enemy = new Enemy("Enemies - Bullet Kin.png", renderer, 500.0f, 400.0f);
    lastTime = SDL_GetTicks();
}

void Game::handleEvents() {
    InputManager::GetInstance()->Listen();
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) isRunning = false;
    }
}

void Game::update() {
    Uint32 currentTime = SDL_GetTicks();
    float deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;

    if (player) player->Update(deltaTime);

    if (player) {
        Game::camera.x = player->position.x + (player->width * GLOBAL_SCALE) / 2 - (Game::camera.w / 2);
        Game::camera.y = player->position.y + (player->height * GLOBAL_SCALE) / 2 - (Game::camera.h / 2);
    }

    if (Game::camera.x < 0) Game::camera.x = 0;
    if (Game::camera.y < 0) Game::camera.y = 0;
    if (Game::camera.x > ROOM_WIDTH - Game::camera.w) Game::camera.x = ROOM_WIDTH - Game::camera.w;
    if (Game::camera.y > ROOM_HEIGHT - Game::camera.h) Game::camera.y = ROOM_HEIGHT - Game::camera.h;

    if (enemy && player) {
        Vector2D playerCenter(player->position.x + 36, player->position.y + 40);
        enemy->Update(deltaTime, playerCenter);
    }

    // -------------------------------------------------------------
    // ★ 3-1. 충돌 판정 (플레이어 총알 -> 적)
    // -------------------------------------------------------------
    if (player && enemy && enemy->IsAlive()) {
        for (auto b : player->GetBullets()) {
            if (CheckCollision(b, enemy)) {
                enemy->TakeDamage(b->GetDamage(), b->velocity); // double 데미지 적용
                b->Destroy();
            }
        }
    }

    // -------------------------------------------------------------
    // ★ 3-2. 충돌 판정 (적 총알 -> 플레이어)
    // -------------------------------------------------------------
    if (player && enemy && !player->IsRolling()) {
        for (auto b : enemy->GetBullets()) {
            if (CheckCollision(b, player)) {
                player->TakeDamage((int)b->GetDamage()); // int로 변환해서 적용
                b->Destroy();
            }
        }
    }

    // -------------------------------------------------------------
    // ★ 3-3. 몸통 박치기 판정
    // -------------------------------------------------------------
    if (player && enemy && enemy->IsAlive()) {
        if (CheckCollision(player, enemy)) {
            if (player->IsRolling()) {
                SDL_Rect pRect = player->GetDestRect();
                SDL_Rect eRect = enemy->GetDestRect();
                Vector2D pCenter(pRect.x + pRect.w / 2.0f, pRect.y + pRect.h / 2.0f);
                Vector2D eCenter(eRect.x + eRect.w / 2.0f, eRect.y + eRect.h / 2.0f);
                Vector2D knockbackDir = eCenter - pCenter;

                enemy->TakeDamage(1.0, knockbackDir); // 몸통 박치기도 double 데미지로!
            }
            else {
                player->TakeDamage(1);
            }
        }
    }

    // -------------------------------------------------------------
    // ★ 4. 적 사망 처리
    // -------------------------------------------------------------
    if (enemy && enemy->IsDead()) {
        std::cout << "2초 경과: 시체 정리 완료" << std::endl;
        delete enemy;
        enemy = nullptr;
    }
}

void Game::render() {
    // 1. 방 밖의 허공 지우기 (가장 밑바닥)
    SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
    SDL_RenderClear(renderer);

    // 2. 방 바닥 및 벽 그리기
    SDL_Rect roomRect = { 0 - Game::camera.x, 0 - Game::camera.y, ROOM_WIDTH, ROOM_HEIGHT };
    SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
    SDL_RenderFillRect(renderer, &roomRect);

    SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
    for (int i = 0; i < 10; ++i) {
        SDL_Rect wallRect = { roomRect.x + i, roomRect.y + i, roomRect.w - (i * 2), roomRect.h - (i * 2) };
        SDL_RenderDrawRect(renderer, &wallRect);
    }

    // 3. 오브젝트 그리기 (바닥 위에 캐릭터)
    if (enemy) enemy->Render(renderer);
    if (player) player->Render(renderer);

    // -------------------------------------------------------------
    // ★ 4. UI 그리기 (무조건 맨 마지막에 그려야 화면 제일 위에 덮어씌워집니다!)
    // -------------------------------------------------------------
    if (player) {
        int currentHp = player->GetHP();

        for (int i = 0; i < 3; ++i) {
            SDL_Rect uiRect = { 20 + (i * 40), 20, 30, 30 };

            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255); // 빈 하트
            SDL_RenderFillRect(renderer, &uiRect);

            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255); // 꽉 찬 하트

            if (currentHp >= (i + 1) * 2) {
                SDL_RenderFillRect(renderer, &uiRect);
            }
            else if (currentHp == (i * 2) + 1) {
                SDL_Rect halfRect = { uiRect.x, uiRect.y, uiRect.w / 2, uiRect.h };
                SDL_RenderFillRect(renderer, &halfRect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

void Game::clean() {
    if (player) delete player;
    if (enemy) delete enemy;

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    IMG_Quit();
    SDL_Quit();
}

// ★ 추가: 방금 Game.h에 선언한 충돌 검사 함수의 몸통 부분!
bool Game::CheckCollision(GameObject* a, GameObject* b) {
    // a가 이미 죽은 총알이거나, b가 죽은 총알이면 충돌 안 함
    if (!a || !b) return false;

    SDL_Rect recA = a->GetDestRect();
    SDL_Rect recB = b->GetDestRect();

    // AABB (Axis-Aligned Bounding Box) 충돌 알고리즘
    return (recA.x < recB.x + recB.w &&
        recA.x + recA.w > recB.x &&
        recA.y < recB.y + recB.h &&
        recA.y + recA.h > recB.y);
}