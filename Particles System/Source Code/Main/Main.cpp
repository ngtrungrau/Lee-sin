#include"HeaderFile.h"
int main()
{
    GLFWwindow* window;
    if (!Initial(window)) return -1;


    
    while (!glfwWindowShouldClose(window))
    {
       
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}


