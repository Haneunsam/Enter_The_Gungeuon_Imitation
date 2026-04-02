#pragma once

// ==========================================
// [1. 해상도 및 카메라 설정]
// ==========================================
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

// ==========================================
// [2. 맵(방) 설정]
// ==========================================
constexpr int ROOM_WIDTH = 2000;
constexpr int ROOM_HEIGHT = 1500;

// ==========================================
// [3. 게임 전역 스케일 (스프라이트 배율)]
// ==========================================
constexpr float GLOBAL_SCALE = 2.5f;

// ==========================================
// [4. 밸런스 / AI 기획 수치]
// ==========================================
// 플레이어
constexpr int PLAYER_ROLL_DISTANCE = 180; // 구르기 이동 거리

// 적 (Bullet Kin) AI 거리
constexpr float ENEMY_ATTACK_RANGE = 400.0f;   // 사격 시작 거리
constexpr float ENEMY_STOP_DISTANCE = 250.0f;  // 다가오기 멈추는 거리
constexpr float ENEMY_RETREAT_DISTANCE = 150.0f; // 뒷걸음질 치는 거리

// ==========================================
// [5. 이동 속도 및 사격 쿨타임 (밸런스)]
// ==========================================
// 플레이어 설정
constexpr float PLAYER_SPEED = 250.0f;      // 플레이어 기본 걷기 속도
constexpr int PLAYER_FIRE_RATE = 150;       // 플레이어 연사 속도 (ms)

// 적 (Bullet Kin) 설정
constexpr float ENEMY_SPEED = 100.0f;       // 적 기본 이동 속도
constexpr int ENEMY_FIRE_RATE = 1000;       // 적 사격 쿨타임 (ms)