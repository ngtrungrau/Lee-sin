#include"HeaderFile.h"
#include<thread>
#include<chrono>
#define MAX_QUADS   10000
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
void GetMouseNDC(GLFWwindow* window, float& outX, float& outY)
{
    double xpos = 0.0, ypos = 0.0;
    glfwGetCursorPos(window, &xpos, &ypos);

    int width = 0, height = 0;
    glfwGetWindowSize(window, &width, &height);

    if (width > 0 && height > 0)
    {
        // X: [0, width] -> [-1.0, 1.0]
        outX = static_cast<float>(xpos / width) * 2.0f - 1.0f;
        // Y: [0, height] (trên xuống dưới) -> [1.0, -1.0] (dưới lên trên)
        outY = 1.0f - static_cast<float>(ypos / height) * 2.0f;
    }
}

void Fall(Vertex* start, Vertex* end,float speed)
{
    while (start < end)
    {
        start->y -= speed;
        start++;
    }
}

int main()
{
    GLFWwindow* window;
    if (!Initial(window)) return -1;


    // 1. Cấp phát RAM trên CPU
    Vertex* buffer = new Vertex[MAX_VERTEX];
    unsigned int* indices = new unsigned int[MAX_INDICES];

    // 2. Điền sẵn quy luật Index cho toàn bộ MAX_QUADS (0,1,2, 2,3,0 | 4,5,6, 6,7,4...)
    unsigned int offset = 0;
    for (unsigned int i = 0; i < MAX_INDICES; i += 6)
    {
        indices[i + 0] = offset + 0;
        indices[i + 1] = offset + 1;
        indices[i + 2] = offset + 2;

        indices[i + 3] = offset + 2;
        indices[i + 4] = offset + 3;
        indices[i + 5] = offset + 0;

        offset += 4;
    }
    VertexBuffer vbo(MAX_VERTEX * sizeof(Vertex)); //vbo

    IndexBuffer ibo(indices, MAX_INDICES); //ibo

    VaoLayout layout;// Layout
    layout.Add(GL_FLOAT, 3).Add(GL_FLOAT, 4).Add(GL_FLOAT, 2).Add(GL_FLOAT, 1);

    Vao vao; //vao
    vao.Set(&vbo, &ibo, layout);

    //Shader shader()
   
    //Default texture
    unsigned int white_data = 0xffffffff;
    Texture white_texture(1, 1, &white_data);
    white_texture.Bind(0);
    Shader default_shader("Shader/Default_Shader.shader");

    int samplers[32];
    for (int i = 0; i < 32; i++) samplers[i] = i;
    default_shader.Bind();
    default_shader.SetUniform1iv("u_Textures", 32, samplers);
   


    int count = 0;
    float x = -1.0f;
    float y = 0.6f;
    const float size = 0.03f;
    const float pace = 0.2f;
    const float minBound = -1.0f;
    const float maxBound = 1.0f - size; // 0.6f
    Vertex* p = buffer;
    float quadColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    Vec2 pre_mouse = {};
    while (!glfwWindowShouldClose(window) && count < MAX_QUADS)
    {
        Renderer::getInstance().Clear();

        Vec2 cur_mous;
        Vec2 dir;
        GetMouseNDC(window, cur_mous.x, cur_mous.y);
        dir = cur_mous - pre_mouse;
        pre_mouse = cur_mous;
        p = CreateQuad(p, cur_mous.x, cur_mous.y, size, quadColor, 0.0f);
        Fall(buffer, buffer + count * 4,0.002f);
        vbo.setData(buffer, sizeof(Vertex) * 4 * count);
        Renderer::getInstance().Draw(vao, default_shader, 6 * count);
        count++;
        glfwSwapBuffers(window);
        glfwPollEvents();
        //std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    glfwTerminate();
    delete[] buffer;
    delete[] indices;
    return 0;
}


