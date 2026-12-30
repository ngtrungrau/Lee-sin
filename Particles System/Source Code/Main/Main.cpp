#include"HeaderFile.h"
int main()
{
    GLFWwindow* window;
    if (!Initial(window)) return -1;
    Renderer::getInstance().Init();


   
    while (!glfwWindowShouldClose(window))
    {
        Renderer::getInstance().Clear();

        Renderer::getInstance().DrawQuad({ 0.0f,0.0f,0.0f }, { 30.0f,40.0f }, { 1.0f,1.0f,1.0f,1.0f });
        Renderer::getInstance().EndBatch();
        Renderer::getInstance().Flush();
        std::cout << DeltaTime::getInstance().Value() << '\n';




        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}


