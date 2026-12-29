#include"HeaderFile.h"
int main()
{
    GLFWwindow* window;
    if (!Initial(window)) return -1;
    Renderer::getInstance().Init();


    Mat4 ortho_project;
    ortho_project.Ortho(-WIDTH_WINDOW / 2.0f, WIDTH_WINDOW / 2.0f, -HEIGHT_WINDOW / 2.0f, HEIGHT_WINDOW / 2.0f, -1.0f, 1.0f);
    while (!glfwWindowShouldClose(window))
    {
        Renderer::getInstance().DrawQuad({ 0.0f,0.0f,0.0f }, { 30.0f,40.0f }, { 1.0f,1.0f,1.0f,1.0f });
        Renderer::getInstance().EndBatch();
        Renderer::getInstance().Flush();





        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}


