#pragma once
#include "Maths.h"
#include "Platform.h"
#include <cmath>
#include <glfw3.h>
enum class Key : int
{
    // Chữ cái A - Z
    A = GLFW_KEY_A,
    B = GLFW_KEY_B,
    C = GLFW_KEY_C,
    D = GLFW_KEY_D,
    E = GLFW_KEY_E,
    F = GLFW_KEY_F,
    G = GLFW_KEY_G,
    H = GLFW_KEY_H,
    I = GLFW_KEY_I,
    J = GLFW_KEY_J,
    K = GLFW_KEY_K,
    L = GLFW_KEY_L,
    M = GLFW_KEY_M,
    N = GLFW_KEY_N,
    O = GLFW_KEY_O,
    P = GLFW_KEY_P,
    Q = GLFW_KEY_Q,
    R = GLFW_KEY_R,
    S = GLFW_KEY_S,
    T = GLFW_KEY_T,
    U = GLFW_KEY_U,
    V = GLFW_KEY_V,
    W = GLFW_KEY_W,
    X = GLFW_KEY_X,
    Y = GLFW_KEY_Y,
    Z = GLFW_KEY_Z,

    // Số 0 - 9
    Num0 = GLFW_KEY_0,
    Num1 = GLFW_KEY_1,
    Num2 = GLFW_KEY_2,
    Num3 = GLFW_KEY_3,
    Num4 = GLFW_KEY_4,
    Num5 = GLFW_KEY_5,
    Num6 = GLFW_KEY_6,
    Num7 = GLFW_KEY_7,
    Num8 = GLFW_KEY_8,
    Num9 = GLFW_KEY_9,

    // Mũi tên
    Up = GLFW_KEY_UP,
    Down = GLFW_KEY_DOWN,
    Left = GLFW_KEY_LEFT,
    Right = GLFW_KEY_RIGHT,

    // Phím điều khiển hay dùng
    Space = GLFW_KEY_SPACE,
    Enter = GLFW_KEY_ENTER,
    Escape = GLFW_KEY_ESCAPE,
    Tab = GLFW_KEY_TAB,
    Backspace = GLFW_KEY_BACKSPACE,
    LeftShift = GLFW_KEY_LEFT_SHIFT,
    RightShift = GLFW_KEY_RIGHT_SHIFT,
    LeftCtrl = GLFW_KEY_LEFT_CONTROL,
    RightCtrl = GLFW_KEY_RIGHT_CONTROL,
    LeftAlt = GLFW_KEY_LEFT_ALT,
    RightAlt = GLFW_KEY_RIGHT_ALT
};

enum class Mouse : int
{
    Left = GLFW_MOUSE_BUTTON_LEFT,
    Right = GLFW_MOUSE_BUTTON_RIGHT,
    Middle = GLFW_MOUSE_BUTTON_MIDDLE
};
class KeyBoard
{
private:
    GLFWwindow* m_Window = nullptr;

    // Lưu trạng thái bàn phím / chuột của frame trước để bắt sự kiện "vừa mới ấn" (Pressed) và "vừa thả" (Released)
    bool m_Keys[GLFW_KEY_LAST + 1]{};
    bool m_PrevKeys[GLFW_KEY_LAST + 1]{};

    bool m_MouseButtons[GLFW_MOUSE_BUTTON_LAST + 1]{};
    bool m_PrevMouseButtons[GLFW_MOUSE_BUTTON_LAST + 1]{};

    // Vị trí và hướng di chuyển chuột
    Vec2 m_MousePos{ 0.0f, 0.0f };
    Vec2 m_PrevMousePos{ 0.0f, 0.0f };
    Vec2 m_MouseDelta{ 0.0f, 0.0f };
    bool m_FirstMouse = true;

    KeyBoard() = default;
    ~KeyBoard() = default;

public:
    KeyBoard(const KeyBoard&) = delete;
    KeyBoard& operator=(const KeyBoard&) = delete;

    static KeyBoard& getInstance()
    {
        static KeyBoard instance;
        return instance;
    }

    // Gọi 1 lần sau khi tạo GLFWwindow
    void Init(GLFWwindow* window);

    // Gọi 1 lần mỗi đầu vòng lặp while (trước khi xử lý logic game)
    void Update();

    // --- Bàn phím ---
    bool IsKeyDown(int key) const;      // Đang giữ phím (dùng cho di chuyển WASD)
    bool IsKeyPressed(int key) const;   // Vừa mới ấn xuống 1 lần (dùng cho bắn, nhảy, pause)
    bool IsKeyReleased(int key) const;  // Vừa mới thả phím ra

    bool IsKeyDown(Key key) const { return IsKeyDown(static_cast<int>(key)); }
    bool IsKeyPressed(Key key) const { return IsKeyPressed(static_cast<int>(key)); }
    bool IsKeyReleased(Key key) const { return IsKeyReleased(static_cast<int>(key)); }
    // --- Chuột ---
    bool IsMouseDown(int button) const;      // Đang giữ nút chuột (vd: GLFW_MOUSE_BUTTON_LEFT)
    bool IsMousePressed(int button) const;   // Vừa mới click 1 lần
    bool IsMouseReleased(int button) const;  // Vừa mới thả nút chuột

    bool IsMouseDown(Mouse btn) const { return IsMouseDown(static_cast<int>(btn)); }
    bool IsMousePressed(Mouse btn) const { return IsMousePressed(static_cast<int>(btn)); }
    bool IsMouseReleased(Mouse btn) const { return IsMouseReleased(static_cast<int>(btn)); }
    // Vị trí chuột theo tọa độ cửa sổ gốc (gốc 0,0 ở góc trên trái)
    Vec2 GetMousePos() const;

    // Vị trí chuột theo đúng hệ tọa độ Ortho tâm (0,0) ở giữa màn hình của Renderer
    Vec2 GetMouseWorldPos() const;

    // Hướng / độ lệch chuột so với frame trước (Delta)
    Vec2 GetMouseDelta() const;

    // Vector hướng chuột chuẩn hóa từ 1 điểm (vd: vị trí tàu) tới vị trí chuột (dùng để ngắm bắn)
    Vec2 GetMouseDirection(const Vec2& fromPos) const;
};
