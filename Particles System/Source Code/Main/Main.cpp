// main.cpp
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "HeaderFile.h"
#include "AstroDodge.h"

static Vec3 RandomSpawnPos()
{
    float halfW = WIDTH_WINDOW * 0.5f + 60.0f;
    float halfH = HEIGHT_WINDOW * 0.5f + 60.0f;
    int side = std::rand() % 4;
    if (side == 0) return { -halfW, static_cast<float>((std::rand() % static_cast<int>(HEIGHT_WINDOW)) - HEIGHT_WINDOW * 0.5f), 0.0f };
    if (side == 1) return { halfW, static_cast<float>((std::rand() % static_cast<int>(HEIGHT_WINDOW)) - HEIGHT_WINDOW * 0.5f), 0.0f };
    if (side == 2) return { static_cast<float>((std::rand() % static_cast<int>(WIDTH_WINDOW)) - WIDTH_WINDOW * 0.5f),  halfH, 0.0f };
    return { static_cast<float>((std::rand() % static_cast<int>(WIDTH_WINDOW)) - WIDTH_WINDOW * 0.5f), -halfH, 0.0f };
}

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GLFWwindow* window = nullptr;
    if (!Initial(window)) return -1;

    Renderer& renderer = Renderer::getInstance();
    KeyBoard& input = KeyBoard::getInstance();

    renderer.Init();
    input.Init(window);

    Texture lee_sin_avt("Texture/Lee_sin.png");
    Texture sonic_texture("Texture/Sonic_wave.png");
    Texture master_yi_texture("Texture/Master_yi.png");

    Player player("Lee sin", { 0.0f, 0.0f, 0.0f }, { 80.0f, 80.0f }, 450.0f, { 1.0f, 1.0f, 1.0f, 1.0f }, lee_sin_avt.GetId());
    SonicWave sonic_wave("sonic_wave", { 0.0f, 0.0f, 0.0f }, { 35.0f, 35.0f }, 1400.0f, { 0.0f, 0.85f, 1.0f, 1.0f }, sonic_texture.GetId());
    std::vector<Asteroid> asteroids;

    float spawnTimer = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        input.Update();
        float delta_time = DeltaTime::getInstance().Value();

        // Spawn thiên thạch mỗi 1.2s
        spawnTimer -= delta_time;
        if (spawnTimer <= 0.0f)
        {
            spawnTimer = 1.2f;
            asteroids.emplace_back("asteroid", RandomSpawnPos(), Vec2{ 60.0f, 60.0f }, 110.0f, Vec4{ 0.8f, 0.8f, 0.8f, 1.0f }, master_yi_texture.GetId());
        }

        // Player input & update
        player.UpdateCooldowns(delta_time);
        player.Move();
        player.skillQ(sonic_wave, asteroids);
        player.skillW();
        player.skillE(asteroids);
        player.skillR(asteroids);
        player.UpdateMove(delta_time);

        // Update SonicWave Q1
        if (sonic_wave.isActive)
        {
            sonic_wave.UpdateMove(delta_time);
            for (auto& ast : asteroids)
            {
                if (ast.isActive && Entity::checkAABB(sonic_wave, ast))
                {
                    sonic_wave.Hit(ast);
                    break;
                }
            }
        }

        // Update Asteroids & va chạm R combo + Player
        for (size_t i = 0; i < asteroids.size(); ++i)
        {
            Asteroid& ast = asteroids[i];
            if (!ast.isActive) continue;

            ast.Update(delta_time, player.pos.xy);

            // Nếu đang bị sút bởi R -> đụng nổ dây chuyền
            if (ast.isKicked)
            {
                for (size_t j = 0; j < asteroids.size(); ++j)
                {
                    if (i == j || !asteroids[j].isActive) continue;
                    if (Entity::checkAABB(ast, asteroids[j]))
                    {
                        asteroids[j].isActive = false;
                        player.score += 15;
                    }
                }
            }
            // Va chạm Player vs Asteroid
            else if (player.state != PlayerState::DashingQ && Entity::checkAABB(player, ast))
            {
                ast.isActive = false;
                if (player.shieldTimer <= 0.0f)
                {
                    player.hp -= 1;
                }
            }
        }

        // Dọn dẹp thiên thạch đã bị hủy (nhưng đừng xóa khi đang là qTarget)
        asteroids.erase(
            std::remove_if(asteroids.begin(), asteroids.end(),
                [&](const Asteroid& a) { return !a.isActive && &a != player.qTarget; }),
            asteroids.end()
        );

        // Reset nhanh khi hết máu
        if (player.hp <= 0)
        {
            player.hp = 3;
            player.score = 0;
            player.pos = { 0.0f, 0.0f, 0.0f };
            player.state = PlayerState::Normal;
            player.qTarget = nullptr;
            asteroids.clear();
        }

        // Cập nhật tiêu đề cửa sổ hiển thị Score / HP / CD
        std::string title = "AstroDodge Lee Sin | Score: " + std::to_string(player.score) +
            " | HP: " + std::to_string(player.hp) +
            " | Q:" + (player.cd.Q <= 0.0f ? "RDY" : std::to_string(static_cast<int>(player.cd.Q) + 1)) +
            " W:" + (player.cd.W <= 0.0f ? "RDY" : std::to_string(static_cast<int>(player.cd.W) + 1)) +
            " E:" + (player.cd.E <= 0.0f ? "RDY" : std::to_string(static_cast<int>(player.cd.E) + 1)) +
            " R:" + (player.cd.R <= 0.0f ? "RDY" : std::to_string(static_cast<int>(player.cd.R) + 1));
        glfwSetWindowTitle(window, title.c_str());

        // Render 1 batch duy nhất
        renderer.Clear();
        renderer.BeginBatch();

        if (player.waveE.active)
        {
            float d = player.waveE.radius * 2.0f;
            Vec3 ePos = { player.waveE.center.x - player.waveE.radius, player.waveE.center.y - player.waveE.radius, 0.0f };
            renderer.DrawQuad(ePos, { d, d }, { 1.0f, 0.6f, 0.1f, 0.35f });
        }

        for (const auto& ast : asteroids)
        {
            if (ast.isActive)
                renderer.DrawQuad(ast.pos, ast.size,ast.texId, ast.color);
        }

        if (sonic_wave.isActive)
        {
            renderer.DrawQuad(sonic_wave.pos, sonic_wave.size,sonic_wave.texId ,sonic_wave.color);
        }

        if (player.shieldTimer > 0.0f)
        {
            Vec3 shieldPos = { player.pos.x - 10.0f, player.pos.y - 10.0f, 0.0f };
            renderer.DrawQuad(shieldPos, { player.size.x + 20.0f, player.size.y + 20.0f }, { 1.0f, 1.0f, 1.0f, 1.0f });
        }

        renderer.DrawQuad(player.pos, player.size, player.texId, player.color);

        renderer.EndBatch();
        renderer.Flush();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer.Shutdown();
    glfwTerminate();
    return 0;
}