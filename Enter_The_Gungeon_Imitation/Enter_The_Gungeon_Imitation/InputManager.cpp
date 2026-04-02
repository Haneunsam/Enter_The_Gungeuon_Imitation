#include "InputManager.h"

// 싱글톤 인스턴스 초기화
InputManager* InputManager::s_Instance = nullptr;

InputManager::InputManager() {
    // 생성 시 현재 키보드 상태 배열의 시작 주소를 가져옵니다.
    keyStates = SDL_GetKeyboardState(nullptr);
}

void InputManager::Listen() {
    // SDL 이벤트 큐를 처리하는 곳에서 펌프질을 해줘야 상태가 갱신됩니다.
    // (Game::handleEvents 에서 SDL_PollEvent가 이 역할을 일부 대신해주지만,
    // 입력 매니저의 독립성을 위해 명시적으로 상태를 업데이트합니다.)
    SDL_PumpEvents();
}

bool InputManager::GetKeyDown(SDL_Scancode key) {
    // 해당 키가 1(눌림)이면 true 반환
    if (keyStates != nullptr) {
        return keyStates[key] == 1;
    }
    return false;
}

Vector2D InputManager::GetMousePosition() {
    int x, y;
    SDL_GetMouseState(&x, &y);
    return Vector2D((float)x, (float)y);
}

bool InputManager::GetMouseButtonDown(int buttonName) {
    int x, y;
    Uint32 mouseState = SDL_GetMouseState(&x, &y);

    // buttonName: SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT 등
    if (mouseState & SDL_BUTTON(buttonName)) {
        return true;
    }
    return false;
}