#include"HeaderFile.h"
#define MAX_QUADS   1000
#define MAX_VERTEX  (MAX_QUADS * 4)
#define MAX_INDICES (MAX_QUADS * 6)

Vertex* CreateQuad(Vertex* target, float x, float y, float size, const float color[4], float texIndex)
{
    // Đỉnh 0: Dưới - Trái
    target->x = x;        target->y = y;        target->z = 0.0f;
    target->r = color[0]; target->g = color[1]; target->b = color[2]; target->a = color[3];
    target->u = 0.0f;     target->v = 0.0f;
    target->texture_index = texIndex;
    target++;

    // Đỉnh 1: Dưới - Phải
    target->x = x + size; target->y = y;        target->z = 0.0f;
    target->r = color[0]; target->g = color[1]; target->b = color[2]; target->a = color[3];
    target->u = 1.0f;     target->v = 0.0f;
    target->texture_index = texIndex;
    target++;

    // Đỉnh 2: Trên - Phải
    target->x = x + size; target->y = y + size; target->z = 0.0f;
    target->r = color[0]; target->g = color[1]; target->b = color[2]; target->a = color[3];
    target->u = 1.0f;     target->v = 1.0f;
    target->texture_index = texIndex;
    target++;

    // Đỉnh 3: Trên - Trái
    target->x = x;        target->y = y + size; target->z = 0.0f;
    target->r = color[0]; target->g = color[1]; target->b = color[2]; target->a = color[3];
    target->u = 0.0f;     target->v = 1.0f;
    target->texture_index = texIndex;
    target++;

    return target;
}
int main()
{
    GLFWwindow* window;
    if (!Initial(window)) return -1;


    Vertex* buffer = new Vertex[MAX_VERTEX];
    unsigned int* ibo = new unsigned int[MAX_VERTEX / 4 * 6];
    //VertexBuffer vbo(MAX_VERTEX * sizeof(Vertex));
    
    

   

    while (!glfwWindowShouldClose(window))
    {

      

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}


