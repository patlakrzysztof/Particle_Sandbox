#include <SFML/Graphics.hpp>
#include "App.h"
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <thread>

int main()
{
	// 1. Inicialization GLFW
    if (!glfwInit()) {
        std::cerr << "Nie udało się zainicjalizować GLFW!" << std::endl;
        return -1;
    }

    // OpenGL Version (np. 3.3 Core Profile)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    // Creates Imgui window
    GLFWwindow* window = glfwCreateWindow(550, 500, "Symulacja Piasku - ImGui + SFML", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // V-sync enabled

    // Context inicialization
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enables keyboard
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;   // Enables docking

    // Picks style
    ImGui::StyleColorsDark();

    // 3. Initialization of platform and renderer for ImGui
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // background color
    ImVec4 clear_color = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);

    std::unique_ptr<App> app = nullptr; // Aplication doesnt exists at start

    Settings settings;
    int brushSize = settings.hoverRadius;
    int particleSize = settings.particleSize;
    int windowWidth = settings.windowWidth;
    int windowHeight = settings.windowHeight;
    int fps = settings.fps;
    bool drippingSand = settings.drippingSand;

    const std::vector<ParticleType> particlesToDrawInUI = {ParticleType::Sand, ParticleType::Wood, ParticleType::Water, ParticleType::Gas, ParticleType::Fire};
    std::vector<ParticleOption> particlePalette;
    ParticleType activeType = ParticleType::Sand;

    for (ParticleType particleType : particlesToDrawInUI) {
        particlePalette.push_back({getParticleName(particleType), particleType, getImGuiParticleColor(particleType)});
    }

    // 4. Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Start new frame in ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --------------------------------------------------------
        // Drawing UI
        // --------------------------------------------------------
        ImGui::Begin("Simulation Control Panel");

        if (ImGui::Button("Run simulation")) {
            app = std::make_unique<App>(settings); // we create applicaton object here
            app->initWindow(); // Open the sfml window
        }

        ImGui::Text("Aplikacja dziala w: %.1f FPS", ImGui::GetIO().Framerate);

        if (app == nullptr) {
            if (ImGui::SliderInt("Wielkosc Elementu", &particleSize, 1, 20)) {
                settings.particleSize = particleSize;
            }
            ImGui::Text("Dla wielkosci elementu mniejszego od 3 siatka nie bedzie rysowana");
            if (ImGui::SliderInt("Szerokosc Okna", &windowWidth, 200, 1280)) {
                settings.windowWidth = windowWidth;
            }
            if (ImGui::SliderInt("Wysokosc Okna", &windowHeight, 200, 1280)) {
                settings.windowHeight = windowHeight;
            }

        } else {
            ImGui::Text("Wylacz symulacje, aby odblokowac opcje inicjalizacji.");
        }

        // Here we only show elements which can be show when simulation is running
        if (app && app->isWindowOpen()) {
            if (ImGui::SliderInt("Promien pedzla", &brushSize, 0, 20)) {
                app->setBrushRadius(brushSize);
            }
            if (ImGui::SliderInt("FPS", &fps, 10, 300)) {
                settings.fps = fps;
                app->setFps(fps);
            }

            if (settings.particleSize>=3) {
                ImGui::Checkbox("Pokaz siatke", &app->getGridState());
            }
            ImGui::Checkbox("Spadajacy piasek",&app->getDrippingSandState());
            ImGui::Checkbox("Zatrzymaj symulacje", &app->getRunState());

            ImGui::Text("Wybierz typ czasteczki:");

            // Size of button
            ImVec2 buttonSize(20, 20);

            // Drawing buttons in one line
            for (size_t i = 0; i < particlePalette.size(); ++i) {
                const auto& option = particlePalette[i];

                // New id
                ImGui::PushID(static_cast<int>(i));

                // Flags for button
                ImGuiColorEditFlags flags = ImGuiColorEditFlags_None;

                // drawing square with color
                if (ImGui::ColorButton(option.name, option.color, flags, buttonSize)) {
                    activeType = option.type;

                    // setting new brush
                    app->setBrush(activeType);
                }

                // adding tooltip
                if (ImGui::IsItemHovered()) {
                    ImGui::SetTooltip("%s", option.name);
                }

                ImGui::PopID();

                // sets buttons in line
                if (i < particlePalette.size() - 1) {
                    ImGui::SameLine();
                }
            }

        } else {
            ImGui::Text("Uruchom symulacje, aby odblokowac opcje.");
        }

        if (app && !app->isWindowOpen()) {
            app.release();
        }

        ImGui::End();

        // --------------------------------------------------------
        // One frame sfml
        // --------------------------------------------------------
        if (app && app->isWindowOpen()) {
            app->runFrame(); // Do one frame and render it
            glfwMakeContextCurrent(window);
        }

        // --------------------------------------------------------
        // ImGui render
        // --------------------------------------------------------
        ImGui::Render();

        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // 5. Clearing memory
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;


}
