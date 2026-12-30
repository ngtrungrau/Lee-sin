#include"HeaderFile.h"
#include"AstroDodge.h"
int main()
{
    //Setup
    GLFWwindow* window;
    if (!Initial(window)) return -1;

    Renderer& renderer = Renderer::getInstance();
    KeyBoard& input = KeyBoard::getInstance();

    renderer.Init();
    input.Init(window);
    //

    //Work here
    Texture steve_avt("Texture/Steve.png");


    Player player({ 0.0f,0.0f,0.0f }, { 100.0f,100.0f }, 500.0f, { 1.0f,1.0f,1.0f,1.0f },steve_avt.GetId());
    while (!glfwWindowShouldClose(window))
    {
        //Setup
        input.Update();
        renderer.Clear();
        renderer.BeginBatch();
        //

        float delta_time = DeltaTime::getInstance().Value();
        player.Move(delta_time);
       
        renderer.DrawQuad(player.pos, player.size,steve_avt.GetId(),{1.0f,1.0f,1.0f,1.0f});
        renderer.EndBatch();
        renderer.Flush();




        //END
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer.Shutdown();
    glfwTerminate();
    return 0;
}


