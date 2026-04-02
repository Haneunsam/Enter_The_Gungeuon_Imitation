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
    if (player && enemy) {
        // 플레이어의 탄창(총알 배열)을 가져옵니다.
        std::vector<Bullet*>& pBullets = player->GetBullets();

        // 날아가는 모든 총알에 대해 검사합니다.
        for (auto b : pBullets) {
            // 이미 부딪혀서 죽은 총알은 검사 패스
            if (b->IsDead()) continue;

            SDL_Rect bRect = b->GetDestRect(); // 총알의 네모 박스
            SDL_Rect eRect = enemy->GetDestRect(); // 적의 네모 박스

            // ★ AABB 충돌 공식: 두 네모가 겹쳤는가?
            if (bRect.x < eRect.x + eRect.w &&
                bRect.x + bRect.w > eRect.x &&
                bRect.y < eRect.y + eRect.h &&
                bRect.h + bRect.y > eRect.y)
            {
                // 충돌 발생!
                std::cout << "Hit!" << std::endl; // 콘솔창에 확인용 출력

                b->Destroy();         // 1. 총알 파괴 (삭제 상태로 만듦)
                enemy->TakeDamage(1); // 2. 적 체력 1 깎기
            }
        }

        if (player && enemy && !player->IsRolling()) { // ★ 플레이어가 구르고 있지 않을 때만 맞습니다!
            std::vector<Bullet*>& eBullets = enemy->GetBullets();

            for (auto b : eBullets) {
                if (b->IsDead()) continue;

                SDL_Rect bRect = b->GetDestRect();
                SDL_Rect pRect = player->GetDestRect();

                // AABB 충돌 확인
                if (bRect.x < pRect.x + pRect.w &&
                    bRect.x + bRect.w > pRect.x &&
                    bRect.y < pRect.y + pRect.h &&
                    bRect.h + bRect.y > pRect.y)
                {
                    std::cout << "Player Hit!" << std::endl;
                    b->Destroy(); // 맞은 총알 지우기

                    // TODO: 플레이어 체력 깎는 로직 추가 (나중에 체력 UI 만들 때 구현!)
                }
            }
        }

        // -------------------------------------------------------------
        // ★ 4. 적 사망 처리 ★
        // -------------------------------------------------------------
        // 적의 체력이 0 이하가 되었다면?
        if (enemy->IsDead()) {
            std::cout << "Enemy Defeated!" << std::endl;
            delete enemy;      // 메모리에서 적을 완벽히 삭제
            enemy = nullptr;   // 빈자리로 만들어주지 않으면 에러가 터집니다!
        }
    }
}

void Game::render() {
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