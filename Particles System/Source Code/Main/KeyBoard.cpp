#include "KeyBoard.h"


void KeyBoard::Init(GLFWwindow* window)
{
    m_Window = window;
    m_FirstMouse = true;

    for (int i = 0; i <= GLFW_KEY_LAST; i++)
    {
        m_Keys[i] = false;
        m_PrevKeys[i] = false;
    }

    for (int i = 0; i <= GLFW_MOUSE_BUTTON_LAST; i++)
    {
        m_MouseButtons[i] = false;
        m_PrevMouseButtons[i] = false;
    }
}

void KeyBoard::Update()
{
    if (!m_Window) return;

    // 1. Cập nhật trạng thái bàn phím
    for (int i = 0; i <= GLFW_KEY_LAST; i++)
    {
        m_PrevKeys[i] = m_Keys[i];
        m_Keys[i] = (glfwGetKey(m_Window, i) == GLFW_PRESS);
    }

    // 2. Cập nhật trạng thái nút chuột
    for (int i = 0; i <= GLFW_MOUSE_BUTTON_LAST; i++)
    {
        m_PrevMouseButtons[i] = m_MouseButtons[i];
        m_MouseButtons[i] = (glfwGetMouseButton(m_Window, i) == GLFW_PRESS);
    }

    // 3. Cập nhật vị trí & độ lệch (delta) của chuột
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(m_Window, &x, &y);

    m_MousePos.x = static_cast<float>(x);
    m_MousePos.y = static_cast<float>(y);

    if (m_FirstMouse)
    {
        m_PrevMousePos = m_MousePos;
        m_MouseDelta = { 0.0f, 0.0f };
        m_FirstMouse = false;
    }
    else
    {
        m_MouseDelta.x = m_MousePos.x - m_PrevMousePos.x;
        // Đảo chiều Y để khớp với hướng lên của OpenGL (tùy chọn: nếu cần Y hướng xuống thì bỏ dấu trừ)
        m_MouseDelta.y = m_PrevMousePos.y - m_MousePos.y;
        m_PrevMousePos = m_MousePos;
    }
}

// --- Bàn phím ---
bool KeyBoard::IsKeyDown(int key) const
{
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return m_Keys[key];
}

bool KeyBoard::IsKeyPressed(int key) const
{
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return m_Keys[key] && !m_PrevKeys[key];
}

bool KeyBoard::IsKeyReleased(int key) const
{
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return !m_Keys[key] && m_PrevKeys[key];
}

// --- Chuột ---
bool KeyBoard::IsMouseDown(int button) const
{
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return m_MouseButtons[button];
}

bool KeyBoard::IsMousePressed(int button) const
{
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return m_MouseButtons[button] && !m_PrevMouseButtons[button];
}

bool KeyBoard::IsMouseReleased(int button) const
{
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return !m_MouseButtons[button] && m_PrevMouseButtons[button];
}

Vec2 KeyBoard::GetMousePos() const
{
    return m_MousePos;
}

Vec2 KeyBoard::GetMouseWorldPos() const
{
    // Đổi từ hệ cửa sổ GLFW (0,0 ở góc trên trái, Y hướng xuống)
    // sang hệ Ortho của Renderer (0,0 ở giữa màn hình, Y hướng lên)
    return {
        m_MousePos.x -WIDTH_WINDOW * 0.5f,
        (HEIGHT_WINDOW * 0.5f) - m_MousePos.y
    };
}

Vec2 KeyBoard::GetMouseDelta() const
{
    return m_MouseDelta;
}

Vec2 KeyBoard::GetMouseDirection(const Vec2& fromPos) const
{
    Vec2 mouseWorld = GetMouseWorldPos();
    Vec2 moving_dir = { mouseWorld.x - fromPos.x, mouseWorld.y - fromPos.y };

    float length = std::sqrt(moving_dir.x * moving_dir.x + moving_dir.y * moving_dir.y);
    if (length > 0.0001f)
    {
        moving_dir.x /= length;
        moving_dir.y /= length;
    }
    return moving_dir;
}