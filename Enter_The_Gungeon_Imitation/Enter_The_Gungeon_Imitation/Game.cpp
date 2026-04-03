#include "Define.h"
#include "Game.h"
#include "InputManager.h"
#include <iostream>
#include "Enemy.h"

SDL_Rect Game::camera = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };

// 안전을 위해 생성자에서 enemy도 nullptr로 초기화해 줍니다.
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

    // 플레이어와 적 객체 생성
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

    // 1. 플레이어 업데이트
    if (player) player->Update(deltaTime);

    // 2. 카메라 추적 및 카메라 가두기 (이건 그대로 둡니다!)
    if (player) {
        // ★ 배율 적용
        Game::camera.x = player->position.x + (player->width * GLOBAL_SCALE) / 2 - (Game::camera.w / 2);
        Game::camera.y = player->position.y + (player->height * GLOBAL_SCALE) / 2 - (Game::camera.h / 2);
    }

    if (Game::camera.x < 0) Game::camera.x = 0;
    if (Game::camera.y < 0) Game::camera.y = 0;
    if (Game::camera.x > ROOM_WIDTH - Game::camera.w) Game::camera.x = ROOM_WIDTH - Game::camera.w;
    if (Game::camera.y > ROOM_HEIGHT - Game::camera.h) Game::camera.y = ROOM_HEIGHT - Game::camera.h;

    // 3. 적 업데이트
    if (enemy && player) {
        Vector2D playerCenter(player->position.x + 36, player->position.y + 40);
        enemy->Update(deltaTime, playerCenter);
    }

    // -------------------------------------------------------------
    // ★ 3. 충돌 판정 (총알 vs 적) ★
    // -------------------------------------------------------------
    if (player && enemy && enemy->IsAlive()) {
        for (auto b : player->GetBullets()) {
            if (CheckCollision(b, enemy)) { // 충돌 시
                // 총알의 double 데미지(5.0 등)를 그대로 전달
                enemy->TakeDamage(b->GetDamage(), b->velocity);
                b->Destroy();
            }
        }
    }

    // [판정 B] 적 총알 -> 플레이어 (Int 형변환)
    if (player && enemy && !player->IsRolling()) {
        for (auto b : enemy->GetBullets()) {
            if (CheckCollision(b, player)) { // 충돌 시
                // 총알 데미지를 int로 변환해서 전달 (1.0 -> 1)
                player->TakeDamage((int)b->GetDamage());
                b->Destroy();
            }
        }
    }

    // -------------------------------------------------------------
    // ★ 3-2. 충돌 판정 (적의 총알 vs 플레이어)
    // -------------------------------------------------------------
    if (player && enemy && !player->IsRolling()) {
        std::vector<Bullet*>& eBullets = enemy->GetBullets();
        for (auto b : eBullets) {
            if (b->IsDead()) continue;
            SDL_Rect bRect = b->GetDestRect();
            SDL_Rect pRect = player->GetDestRect();
            if (bRect.x < pRect.x + pRect.w && bRect.x + bRect.w > pRect.x &&
                bRect.y < pRect.y + pRect.h && bRect.h + bRect.y > pRect.y)
            {
                // ❌ 여기서 출력하던 코드를 지웁니다!
                b->Destroy();
                player->TakeDamage(1);
            }
        }
    }

    // -------------------------------------------------------------
    // ★ 3-3. 몸통 박치기 판정
    // -------------------------------------------------------------
    if (player && enemy && enemy->IsAlive()) {
        SDL_Rect pRect = player->GetDestRect();
        SDL_Rect eRect = enemy->GetDestRect();

        if (pRect.x < eRect.x + eRect.w && pRect.x + pRect.w > eRect.x &&
            pRect.y < eRect.y + eRect.h && pRect.h + pRect.y > eRect.y)
        {
            if (player->IsRolling()) {
                // ... (넉백 코드는 그대로 유지) ...
            }
            else {
                // ❌ 여기서 출력하던 코드도 지웁니다!
                player->TakeDamage(1);
            }
        }
    } // <--- ★ 수정: 여기서 몸통 박치기 판정을 확실히 닫아줍니다!

    // -------------------------------------------------------------
    // ★ 4. 적 사망 처리 ★
    // -------------------------------------------------------------
    // 적의 체력이 0 이하가 되었다면? (이제 바깥으로 나왔으므로 정상 작동!)
    if (enemy && enemy->IsDead()) {
        std::cout << "2초 경과: 시체 정리 완료" << std::endl;
        delete enemy;
        enemy = nullptr;
    }

}

void Game::render() {
    if (player) {
        int currentHp = player->GetHP(); // int 값이므로 0, 1, 2... 명확함

        for (int i = 0; i < 3; ++i) { // 하트 3칸
            SDL_Rect uiRect = { 20 + (i * 40), 20, 30, 30 };

            // 배경 회색 사각형 (빈 하트)
            SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
            SDL_RenderFillRect(renderer, &uiRect);

            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255); // 빨간색

            if (currentHp >= (i + 1) * 2) {
                // 이번 칸 체력이 2 이상 차있으면 꽉 찬 하트
                SDL_RenderFillRect(renderer, &uiRect);
            }
            else if (currentHp == (i * 2) + 1) {
                // 이번 칸 체력이 정확히 1 남았으면 반 칸 하트
                SDL_Rect halfRect = { uiRect.x, uiRect.y, uiRect.w / 2, uiRect.h };
                SDL_RenderFillRect(renderer, &halfRect);
            }
        }
    }

    // 1. 방 밖의 허공 (완전 검은색)
    SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
    SDL_RenderClear(renderer);

    // 2. 방 바닥 그리기 (어두운 회색)
    SDL_Rect roomRect = { 0 - Game::camera.x, 0 - Game::camera.y, ROOM_WIDTH, ROOM_HEIGHT };
    SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
    SDL_RenderFillRect(renderer, &roomRect);

    // ★ 3. 추가: 붉은색 두꺼운 벽(경계선) 그리기
    SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255); // 붉은 벽
    for (int i = 0; i < 10; ++i) { // 10픽셀 두께로 테두리를 겹쳐 그립니다.
        SDL_Rect wallRect = { roomRect.x + i, roomRect.y + i, roomRect.w - (i * 2), roomRect.h - (i * 2) };
        SDL_RenderDrawRect(renderer, &wallRect);
    }

    // 4. 오브젝트 그리기
    if (enemy) enemy->Render(renderer);
    if (player) player->Render(renderer);

    SDL_RenderPresent(renderer);
}

void Game::clean() {
    if (player) delete player;
    if (enemy) delete enemy; // ★ 3번 원인 해결: 메모리 누수 방지

    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    IMG_Quit();
    SDL_Quit();
}