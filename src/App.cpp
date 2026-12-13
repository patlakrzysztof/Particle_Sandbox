#include "App.h"

#include <imgui-SFML.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <iterator>
#include <random>
#include <stdexcept>
#include <system_error>
#include <utility>

#include "simulation/Scenes.h"

namespace {

constexpr unsigned kPanelWidth = 320;
constexpr unsigned kMinWindowHeight = 600;
constexpr int kMaxBrushRadius = 30;

// Materials in the panel, in hotkey order: 1..9, then 0.
constexpr ParticleType kPalette[] = {
    ParticleType::Sand, ParticleType::Stone, ParticleType::Wood,  ParticleType::Water,
    ParticleType::Oil,  ParticleType::Lava,  ParticleType::Acid,  ParticleType::Gas,
    ParticleType::Fire, ParticleType::Ember, ParticleType::Smoke, ParticleType::Steam,
};
constexpr int kPaletteSize = static_cast<int>(std::size(kPalette));

sf::Vector2u windowSizeFor(const Settings& settings) {
    const unsigned worldWidth = static_cast<unsigned>(settings.gridWidth() * settings.particleSize);
    const unsigned worldHeight = static_cast<unsigned>(settings.gridHeight() * settings.particleSize);
    return {worldWidth + kPanelWidth, std::max(worldHeight, kMinWindowHeight)};
}

sf::View viewFor(sf::Vector2u size) {
    return sf::View(sf::FloatRect({0.f, 0.f}, sf::Vector2f(size)));
}

ImVec4 toImColor(Rgb color, float alpha = 1.f) {
    return {color.r / 255.f, color.g / 255.f, color.b / 255.f, alpha};
}

ImVec4 brighten(ImVec4 color, float amount) {
    return {std::min(color.x + amount, 1.f), std::min(color.y + amount, 1.f), std::min(color.z + amount, 1.f),
            color.w};
}

float luminance(Rgb color) {
    return 0.299f * color.r + 0.587f * color.g + 0.114f * color.b;
}

const char* hotkeyLabel(int paletteIndex) {
    static constexpr const char* kLabels[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0"};
    return paletteIndex < 10 ? kLabels[paletteIndex] : nullptr;
}

// A system font with Polish letters; the built-in ImGui font has ASCII only.
void loadFont() {
    ImGuiIO& io = ImGui::GetIO();
    // Basic Latin + Latin-1 + Latin Extended-A (ą, ę, ł, ś, ż, ...) + general punctuation (–, …)
    static constexpr ImWchar kGlyphRanges[] = {0x0020, 0x00FF, 0x0100, 0x017F, 0x2000, 0x206F, 0};
    static constexpr const char* kCandidates[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
    };

    ImFont* font = nullptr;
    for (const char* path : kCandidates) {
        std::error_code error;
        if (std::filesystem::exists(path, error)) {
            font = io.Fonts->AddFontFromFileTTF(path, 17.f, nullptr, kGlyphRanges);
            if (font != nullptr) break;
        }
    }
    if (font == nullptr) io.Fonts->AddFontDefault();

    if (!ImGui::SFML::UpdateFontTexture()) throw std::runtime_error("Cannot build the ImGui font texture");
}

void applyStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 0.f;
    style.WindowBorderSize = 0.f;
    style.WindowPadding = {14.f, 12.f};
    style.FrameRounding = 5.f;
    style.GrabRounding = 5.f;
    style.FramePadding = {8.f, 4.f};
    style.ItemSpacing = {8.f, 6.f};
    style.GrabMinSize = 12.f;
    style.ScrollbarRounding = 6.f;
    style.SeparatorTextBorderSize = 2.f;

    ImVec4* colors = style.Colors;
    const ImVec4 accent{0.98f, 0.55f, 0.20f, 1.f};
    colors[ImGuiCol_WindowBg] = {0.075f, 0.075f, 0.10f, 1.f};
    colors[ImGuiCol_Text] = {0.92f, 0.92f, 0.95f, 1.f};
    colors[ImGuiCol_TextDisabled] = {0.52f, 0.52f, 0.60f, 1.f};
    colors[ImGuiCol_FrameBg] = {0.14f, 0.14f, 0.19f, 1.f};
    colors[ImGuiCol_FrameBgHovered] = {0.19f, 0.19f, 0.26f, 1.f};
    colors[ImGuiCol_FrameBgActive] = {0.23f, 0.23f, 0.31f, 1.f};
    colors[ImGuiCol_Button] = {0.17f, 0.17f, 0.23f, 1.f};
    colors[ImGuiCol_ButtonHovered] = {0.24f, 0.24f, 0.32f, 1.f};
    colors[ImGuiCol_ButtonActive] = {0.30f, 0.30f, 0.40f, 1.f};
    colors[ImGuiCol_SliderGrab] = accent;
    colors[ImGuiCol_SliderGrabActive] = brighten(accent, 0.1f);
    colors[ImGuiCol_CheckMark] = accent;
    colors[ImGuiCol_Header] = {0.17f, 0.17f, 0.23f, 1.f};
    colors[ImGuiCol_HeaderHovered] = {0.24f, 0.24f, 0.32f, 1.f};
    colors[ImGuiCol_HeaderActive] = {0.30f, 0.30f, 0.40f, 1.f};
    colors[ImGuiCol_Separator] = {0.22f, 0.22f, 0.29f, 1.f};
    colors[ImGuiCol_PopupBg] = {0.10f, 0.10f, 0.14f, 0.97f};
}

} // namespace

// ---------------------------------------------------------------------------------------------
// Lifetime
// ---------------------------------------------------------------------------------------------

App::App() : pendingSettings_(settings_), random_(std::random_device{}()) {
    window_.create(sf::VideoMode(windowSizeFor(settings_)), "Particle Sandbox",
                   sf::Style::Titlebar | sf::Style::Close);
    applyFrameLimit();

    if (!ImGui::SFML::Init(window_, false)) throw std::runtime_error("Cannot initialise ImGui-SFML");
    ImGui::GetIO().IniFilename = nullptr; // no imgui.ini next to the executable
    loadFont();
    applyStyle();

    rebuildWorld();
}

App::~App() {
    ImGui::SFML::Shutdown();
}

void App::run() {
    while (window_.isOpen()) {
        while (const std::optional event = window_.pollEvent()) {
            ImGui::SFML::ProcessEvent(window_, *event);
            processEvent(*event);
        }
        if (!window_.isOpen()) break;

        if (rebuildRequested_) {
            rebuildRequested_ = false;
            rebuildWorld();
        }

        const sf::Time frameTime = frameClock_.restart();
        statusTimeLeft_ -= frameTime.asSeconds();
        ImGui::SFML::Update(window_, frameTime);

        applyBrush();
        stepSimulation();
        renderer_->update(*simulation_);
        drawUi();

        if (screenshotRequested_) {
            screenshotRequested_ = false;
            takeScreenshot();
        }

        window_.clear(sf::Color(10, 10, 14));
        renderer_->draw(window_, showGrid_);
        drawBrushPreview();
        ImGui::SFML::Render(window_);
        window_.display();
    }
}

// ---------------------------------------------------------------------------------------------
// World
// ---------------------------------------------------------------------------------------------

void App::rebuildWorld() {
    settings_ = pendingSettings_;
    simulation_ = std::make_unique<Simulation>(settings_.gridWidth(), settings_.gridHeight());
    renderer_ = std::make_unique<SimulationRenderer>(settings_.gridWidth(), settings_.gridHeight(),
                                                     static_cast<unsigned>(settings_.particleSize));

    const sf::Vector2u size = windowSizeFor(settings_);
    if (window_.getSize() != size) window_.setSize(size);
    window_.setView(viewFor(size));

    lastStrokeCell_.reset();
    if (settings_.particleSize < 3) showGrid_ = false;
}

void App::stepSimulation() {
    if (paused_ && !stepRequested_) return;

    const int steps = paused_ ? 1 : stepsPerFrame_;
    sf::Clock timer;
    for (int i = 0; i < steps; ++i) {
        if (dripping_) drip();
        simulation_->step();
    }
    stepRequested_ = false;

    // smoothed, so the number in the panel is readable
    const float ms = timer.getElapsedTime().asSeconds() * 1000.f;
    simulationMs_ = simulationMs_ * 0.9f + ms * 0.1f;
}

void App::drip() {
    const int center = simulation_->width() / 2;
    for (int dx = -1; dx <= 1; ++dx)
        if (random_.chance(0.5f)) simulation_->spawn(center + dx, 0, dripMaterial_);
}

// ---------------------------------------------------------------------------------------------
// Input
// ---------------------------------------------------------------------------------------------

void App::processEvent(const sf::Event& event) {
    if (event.is<sf::Event::Closed>()) {
        window_.close();
        return;
    }
    if (const auto* resized = event.getIf<sf::Event::Resized>()) {
        window_.setView(viewFor(resized->size));
        return;
    }

    const ImGuiIO& io = ImGui::GetIO();

    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (io.WantCaptureKeyboard) return; // typing into a field in the panel

        const int code = static_cast<int>(key->code);
        if (code >= static_cast<int>(sf::Keyboard::Key::Num1) && code <= static_cast<int>(sf::Keyboard::Key::Num9)) {
            brush_ = kPalette[code - static_cast<int>(sf::Keyboard::Key::Num1)];
            return;
        }

        switch (key->code) {
            case sf::Keyboard::Key::Num0:
                brush_ = kPalette[9];
                break;
            case sf::Keyboard::Key::Space:
                paused_ = !paused_;
                break;
            case sf::Keyboard::Key::N:
                paused_ = true;
                stepRequested_ = true;
                break;
            case sf::Keyboard::Key::R:
                simulation_->clear();
                showStatus("Wyczyszczono świat");
                break;
            case sf::Keyboard::Key::G:
                if (settings_.particleSize >= 3) showGrid_ = !showGrid_;
                break;
            case sf::Keyboard::Key::D:
                dripping_ = !dripping_;
                break;
            case sf::Keyboard::Key::S:
                buildDemoScene(*simulation_);
                paused_ = false;
                break;
            case sf::Keyboard::Key::F12:
                screenshotRequested_ = true;
                break;
            default:
                break;
        }
        return;
    }

    if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
        if (io.WantCaptureMouse || wheel->wheel != sf::Mouse::Wheel::Vertical) return;
        brushRadius_ = std::clamp(brushRadius_ + (wheel->delta > 0 ? 1 : -1), 0, kMaxBrushRadius);
    }
}

std::optional<sf::Vector2i> App::cursorCell() const {
    if (!window_.hasFocus() || ImGui::GetIO().WantCaptureMouse) return std::nullopt;

    const sf::Vector2f world = window_.mapPixelToCoords(sf::Mouse::getPosition(window_));
    const float size = static_cast<float>(settings_.particleSize);
    const sf::Vector2i cell(static_cast<int>(std::floor(world.x / size)), static_cast<int>(std::floor(world.y / size)));
    if (!simulation_->inside(cell.x, cell.y)) return std::nullopt;
    return cell;
}

void App::applyBrush() {
    const bool paint = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    const bool erase = sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
    const std::optional<sf::Vector2i> cell = cursorCell();

    if ((!paint && !erase) || !cell) {
        lastStrokeCell_.reset();
        return;
    }

    // Paint along the line from the previous frame's position, so fast strokes have no gaps.
    paintStroke(lastStrokeCell_.value_or(*cell), *cell, erase);
    lastStrokeCell_ = *cell;
}

void App::paintStroke(sf::Vector2i from, sf::Vector2i to, bool erase) {
    const int dx = to.x - from.x;
    const int dy = to.y - from.y;
    const int length = std::max(std::abs(dx), std::abs(dy));
    if (length == 0) {
        paintCircle(to.x, to.y, erase);
        return;
    }

    // circles half a radius apart overlap enough to leave no holes
    const int stride = std::max(1, brushRadius_ / 2);
    for (int i = stride;; i += stride) {
        const int t = std::min(i, length);
        paintCircle(from.x + dx * t / length, from.y + dy * t / length, erase);
        if (t == length) break;
    }
}

void App::paintCircle(int centerX, int centerY, bool erase) {
    const int r = brushRadius_;
    const bool solid = material(brush_).state == State::Solid;
    // Loose materials are sprayed rather than stamped: it looks natural and pours while held.
    const float density = (erase || replaceMode_ || solid) ? 1.f : 0.5f;

    for (int dy = -r; dy <= r; ++dy) {
        for (int dx = -r; dx <= r; ++dx) {
            if (dx * dx + dy * dy > r * r + r) continue; // "+ r" gives a rounder small circle
            const int x = centerX + dx;
            const int y = centerY + dy;

            if (erase)
                simulation_->erase(x, y);
            else if (density >= 1.f || random_.chance(density))
                replaceMode_ ? simulation_->place(x, y, brush_) : simulation_->spawn(x, y, brush_);
        }
    }
}

// ---------------------------------------------------------------------------------------------
// Drawing
// ---------------------------------------------------------------------------------------------

void App::drawBrushPreview() {
    const std::optional<sf::Vector2i> cell = cursorCell();
    if (!cell) return;

    const float size = static_cast<float>(settings_.particleSize);
    const float radius = (static_cast<float>(brushRadius_) + 0.5f) * size;
    const bool erasing = sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
    const Rgb color = erasing ? Rgb{255, 80, 80} : material(brush_).color;

    sf::CircleShape circle(radius, 48);
    circle.setOrigin({radius, radius});
    circle.setPosition({(static_cast<float>(cell->x) + 0.5f) * size, (static_cast<float>(cell->y) + 0.5f) * size});
    circle.setFillColor(sf::Color(color.r, color.g, color.b, 30));
    circle.setOutlineThickness(1.5f);
    circle.setOutlineColor(sf::Color(color.r, color.g, color.b, 200));
    window_.draw(circle);
}

void App::drawUi() {
    const sf::Vector2u windowSize = window_.getSize();
    ImGui::SetNextWindowPos({static_cast<float>(windowSize.x - kPanelWidth), 0.f});
    ImGui::SetNextWindowSize({static_cast<float>(kPanelWidth), static_cast<float>(windowSize.y)});
    ImGui::Begin("Panel", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.58f);

    // --- header and stats -------------------------------------------------------------------
    ImGui::TextColored({0.98f, 0.55f, 0.20f, 1.f}, "PARTICLE SANDBOX");
    ImGui::SameLine();
    ImGui::TextDisabled("  %.0f FPS  ·  %.2f ms", ImGui::GetIO().Framerate, simulationMs_);
    ImGui::Text("Cząsteczki: %zu", simulation_->countParticles());

    const std::optional<sf::Vector2i> hovered = cursorCell();
    if (hovered) {
        const Cell& cell = simulation_->at(hovered->x, hovered->y);
        ImGui::TextDisabled("Pod kursorem: %s  (%d, %d)",
                            cell.type == ParticleType::Empty ? "–" : material(cell.type).name, hovered->x, hovered->y);
    } else {
        ImGui::TextDisabled("Pod kursorem: –");
    }

    // --- materials --------------------------------------------------------------------------
    ImGui::SeparatorText("Materiały");
    drawMaterialPalette();

    // --- brush ------------------------------------------------------------------------------
    ImGui::SeparatorText("Pędzel");
    ImGui::SliderInt("Promień", &brushRadius_, 0, kMaxBrushRadius);
    ImGui::SetItemTooltip("Możesz też użyć kółka myszy");
    ImGui::Checkbox("Zastępuj cząsteczki", &replaceMode_);
    ImGui::SetItemTooltip("Rysuje również po zajętych miejscach");

    ImGui::Checkbox("Źródło u góry (D)", &dripping_);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.f);
    if (ImGui::BeginCombo("##drip", material(dripMaterial_).name)) {
        for (ParticleType type : kPalette) {
            if (ImGui::Selectable(material(type).name, type == dripMaterial_)) dripMaterial_ = type;
        }
        ImGui::EndCombo();
    }

    // --- simulation -------------------------------------------------------------------------
    ImGui::SeparatorText("Symulacja");
    const float third = (ImGui::GetContentRegionAvail().x - 2.f * ImGui::GetStyle().ItemSpacing.x) / 3.f;
    if (ImGui::Button(paused_ ? "Wznów" : "Pauza", {third, 0.f})) paused_ = !paused_;
    ImGui::SetItemTooltip("Spacja");
    ImGui::SameLine();
    if (ImGui::Button("Krok", {third, 0.f})) {
        paused_ = true;
        stepRequested_ = true;
    }
    ImGui::SetItemTooltip("N – jeden krok symulacji");
    ImGui::SameLine();
    if (ImGui::Button("Wyczyść", {third, 0.f})) {
        simulation_->clear();
        showStatus("Wyczyszczono świat");
    }
    ImGui::SetItemTooltip("R");

    ImGui::SliderInt("Prędkość", &stepsPerFrame_, 1, 8, "x%d");
    ImGui::SetItemTooltip("Liczba kroków symulacji na klatkę");

    if (ImGui::Checkbox("VSync", &vsync_)) applyFrameLimit();
    if (!vsync_) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-1.f);
        if (ImGui::SliderInt("##fps", &fpsLimit_, 30, 240, "limit %d FPS")) applyFrameLimit();
    }

    ImGui::BeginDisabled(settings_.particleSize < 3);
    ImGui::Checkbox("Siatka (G)", &showGrid_);
    ImGui::EndDisabled();
    if (settings_.particleSize < 3) ImGui::SetItemTooltip("Siatka wymaga rozmiaru cząstki co najmniej 3 px");

    const float half = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) / 2.f;
    if (ImGui::Button("Przykładowa scena", {half, 0.f})) {
        buildDemoScene(*simulation_);
        paused_ = false;
    }
    ImGui::SetItemTooltip("S");
    ImGui::SameLine();
    if (ImGui::Button("Zrzut ekranu", {half, 0.f})) screenshotRequested_ = true;
    ImGui::SetItemTooltip("F12 – zapisuje PNG do folderu screenshots");

    // --- world ------------------------------------------------------------------------------
    if (ImGui::CollapsingHeader("Ustawienia świata")) {
        ImGui::SliderInt("Rozmiar cząstki", &pendingSettings_.particleSize, 1, 10, "%d px");
        ImGui::SliderInt("Szerokość", &pendingSettings_.worldWidth, 200, 1600, "%d px");
        ImGui::SliderInt("Wysokość", &pendingSettings_.worldHeight, 200, 1000, "%d px");
        ImGui::TextDisabled("Siatka %d × %d = %d komórek", pendingSettings_.gridWidth(),
                            pendingSettings_.gridHeight(), pendingSettings_.gridWidth() * pendingSettings_.gridHeight());

        const bool changed = pendingSettings_ != settings_;
        ImGui::BeginDisabled(!changed);
        if (ImGui::Button("Zastosuj (czyści świat)", {-1.f, 0.f})) rebuildRequested_ = true;
        ImGui::EndDisabled();
    }

    // --- shortcuts --------------------------------------------------------------------------
    if (ImGui::CollapsingHeader("Sterowanie")) {
        static constexpr const char* kShortcuts[][2] = {
            {"LPM / PPM", "rysuj / ścieraj"},
            {"Kółko myszy", "promień pędzla"},
            {"1–9, 0", "wybór materiału"},
            {"Spacja", "pauza"},
            {"N", "jeden krok"},
            {"R", "wyczyść świat"},
            {"D", "źródło u góry"},
            {"S", "przykładowa scena"},
            {"G", "siatka"},
            {"F12", "zrzut ekranu"},
        };
        if (ImGui::BeginTable("shortcuts", 2, ImGuiTableFlags_SizingFixedFit)) {
            for (const auto& [key, action] : kShortcuts) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(key);
                ImGui::TableNextColumn();
                ImGui::TextDisabled("%s", action);
            }
            ImGui::EndTable();
        }
    }

    if (statusTimeLeft_ > 0.f) {
        ImGui::Spacing();
        ImGui::TextColored({0.45f, 0.85f, 0.45f, std::min(1.f, statusTimeLeft_)}, "%s", statusMessage_.c_str());
    }

    ImGui::PopItemWidth();
    ImGui::End();
}

void App::drawMaterialPalette() {
    constexpr int kColumns = 3;
    const ImGuiStyle& style = ImGui::GetStyle();
    const float width = (ImGui::GetContentRegionAvail().x - (kColumns - 1) * style.ItemSpacing.x) / kColumns;
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    for (int i = 0; i < kPaletteSize; ++i) {
        const ParticleType type = kPalette[i];
        const Material& mat = material(type);
        const ImVec4 color = toImColor(mat.color);

        if (i % kColumns != 0) ImGui::SameLine();
        ImGui::PushID(i);
        ImGui::PushStyleColor(ImGuiCol_Button, color);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, brighten(color, 0.08f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, brighten(color, 0.16f));
        ImGui::PushStyleColor(ImGuiCol_Text, luminance(mat.color) > 140.f ? ImVec4{0.08f, 0.08f, 0.1f, 1.f}
                                                                          : ImVec4{1.f, 1.f, 1.f, 1.f});
        if (ImGui::Button(mat.name, {width, 30.f})) brush_ = type;
        ImGui::PopStyleColor(4);

        if (type == brush_) {
            drawList->AddRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), IM_COL32(255, 255, 255, 255),
                              style.FrameRounding, 0, 2.5f);
        }
        if (ImGui::BeginItemTooltip()) {
            ImGui::TextUnformatted(mat.name);
            ImGui::TextDisabled("%s", mat.description);
            if (const char* key = hotkeyLabel(i)) ImGui::TextDisabled("Klawisz: %s", key);
            ImGui::EndTooltip();
        }
        ImGui::PopID();
    }
}

void App::applyFrameLimit() {
    window_.setVerticalSyncEnabled(vsync_);
    window_.setFramerateLimit(vsync_ ? 0u : static_cast<unsigned>(fpsLimit_));
}

void App::takeScreenshot() {
    std::error_code error;
    std::filesystem::create_directories("screenshots", error);

    const std::time_t now = std::time(nullptr);
    char name[64];
    std::strftime(name, sizeof(name), "screenshots/sandbox_%Y%m%d_%H%M%S.png", std::localtime(&now));

    if (renderer_->saveScreenshot(name))
        showStatus(std::string("Zapisano ") + name);
    else
        showStatus("Nie udało się zapisać zrzutu ekranu");
}

void App::showStatus(std::string message) {
    statusMessage_ = std::move(message);
    statusTimeLeft_ = 3.f;
}
