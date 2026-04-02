#pragma once
#include <SDL.h>
#include "Vector2D.h"

class InputManager {
public:
    // 싱글톤 인스턴스 반환 함수
    static InputManager* GetInstance() {
        if (s_Instance == nullptr) {
            s_Instance = new InputManager();
        }
        return s_Instance;
    }

    // 매 프레임 키보드/마우스 상태를 갱신
    void Listen();

    // 특정 키가 현재 눌려 있는지 확인
    bool GetKeyDown(SDL_Scancode key);

    // 마우스 관련 함수
    Vector2D GetMousePosition();
    bool GetMouseButtonDown(int buttonName); // 좌클릭, 우클릭 등

private:
    InputManager(); // 외부에서 new로 생성하지 못하게 막음
    static InputManager* s_Instance;

    const Uint8* keyStates; // 키보드 상태 배열 포인터
};