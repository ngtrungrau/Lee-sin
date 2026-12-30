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


    Player player("Lee sin",{ 0.0f, 0.0f, 0.0f }, {100.0f,100.0f}, 500.0f, {1.0f,1.0f,1.0f,1.0f}, steve_avt.GetId());
    Asteroid asteroid("asteroid",{ 300.0f, 400.0f, 0.0f }, {100.0f,100.0f}, 100.0f, {1.0f,1.0f,1.0f,1.0f}, 0.0f);
    SonicWave sonic_wave("sonic_wave",{ 300.0f, 400.0f, 0.0f }, {100.0f,100.0f}, 100.0f, {1.0f,1.0f,1.0f,1.0f}, 0.0f);
    while (!glfwWindowShouldClose(window))
    {
        //Setup
        input.Update();
        renderer.Clear();
        //
        renderer.BeginBatch();
        float delta_time = DeltaTime::getInstance().Value();
        
        if (input.IsKeyDown(Key::B)) asteroid.isMarked = true;
        player.Move();
        if (!asteroid.isMarked)  player.skillQ(sonic_wave);
        player.skillQ2(asteroid);
        player.UpdateMove(delta_time);
        renderer.DrawQuad(player.pos, player.size,player.texId,player.color);
    
        if (sonic_wave.isActive)
        {
            sonic_wave.UpdateMove(delta_time);
            renderer.DrawQuad(sonic_wave.pos, sonic_wave.size, sonic_wave.color);

        }

        asteroid.MoveTo(player.pos.xy);
        asteroid.UpdateMove(delta_time);
        renderer.DrawQuad(asteroid.pos, asteroid.size, asteroid.color);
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


