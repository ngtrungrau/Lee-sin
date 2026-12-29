#include "HeaderFile.h"

bool Initial(GLFWwindow*& window)
{
    if (!glfwInit())
        return false;

    // Ép dùng OpenGL 3.3 Core Profile để khớp chuẩn VAO và GLSL #version 330 core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(WIDTH_WINDOW,HEIGHT_WINDOW, "MyGl - Particle System", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Bật V-Sync

    GLenum err = glewInit();
    if (GLEW_OK != err)
    {
        std::cout << "GLEW Error: " << glewGetErrorString(err) << '\n';
        glfwDestroyWindow(window);
        glfwTerminate();
        return false; // Bắt buộc return false để dừng chương trình an toàn
    }

    // Bật Blending cho hiệu ứng trong suốt của Particle
    glCall(glEnable(GL_BLEND));
    glCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

    return true;
}