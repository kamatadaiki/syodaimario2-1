#pragma once
#include "project.h"
#include <unordered_map>
#include <vector>
class InputReader {
private:
    char keyState[256] = { 0 };
    char prevKeyState[256] = { 0 };

    // ゲーム内アクションごとのキー設定
    std::unordered_map<int, std::vector<int>> keyBindings;

    InputReader() {
        // デフォルト設定
        keyBindings[LEFT] = { KEY_INPUT_LEFT, KEY_INPUT_A };   // ←キー or A
        keyBindings[RIGHT] = { KEY_INPUT_RIGHT, KEY_INPUT_D };  // →キー or D
        keyBindings[UP] = { KEY_INPUT_UP, KEY_INPUT_W };
        keyBindings[DOWN] = { KEY_INPUT_DOWN, KEY_INPUT_S };
        keyBindings[JUMP] = { KEY_INPUT_SPACE, KEY_INPUT_Z };
        keyBindings[DASH] = { KEY_INPUT_LSHIFT, KEY_INPUT_RSHIFT };
    }
    ~InputReader() {}

public:
    enum Key {
        LEFT,
        RIGHT,
        UP,
        DOWN,
        JUMP,
        DASH,
    };

    static InputReader& Instance() {
        static InputReader instance;
        return instance;
    }

    void Update() {
        for (int i = 0; i < 256; i++) {
            prevKeyState[i] = keyState[i];
        }
        GetHitKeyStateAll(keyState);
    }

    // ==========================
    // 基本的なキー判定
    // ==========================
    bool IsKeyHeld(int dxKey) {
        return keyState[dxKey];
    }

    bool IsKeyDown(int dxKey) {
        return keyState[dxKey] && !prevKeyState[dxKey];
    }

    bool IsKeyUp(int dxKey) {
        return !keyState[dxKey] && prevKeyState[dxKey];
    }

    // ==========================
    // アクション単位で判定
    // ==========================
    bool IsHeld(Key action) {
        for (int dxKey : keyBindings[action]) {
            if (IsKeyHeld(dxKey)) return true;
        }
        return false;
    }

    bool IsDown(Key action) {
        for (int dxKey : keyBindings[action]) {
            if (IsKeyDown(dxKey)) return true;
        }
        return false;
    }

    bool IsUp(Key action) {
        for (int dxKey : keyBindings[action]) {
            if (IsKeyUp(dxKey)) return true;
        }
        return false;
    }

    // ==========================
    // キーバインドを追加 / 上書き
    // ==========================
    void AddKeyBinding(Key action, int dxKey) {
        keyBindings[action].push_back(dxKey);
    }

    void SetKeyBinding(Key action, const std::vector<int>& keys) {
        keyBindings[action] = keys;
    }
};