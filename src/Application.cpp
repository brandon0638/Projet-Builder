#include "Application.h"
#include "glad/glad.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <cstring>
#include <shlobj.h>
#include <windows.h>
#include <fstream>
#include <thread>
#include <chrono>
#include <filesystem>
#include <atomic>
#include <mutex>

namespace fs = std::filesystem;

// ─────────────────────────────────────────────────────────────────────────────
// Colour palette (deep dark IDE)
// ─────────────────────────────────────────────────────────────────────────────
#define COL_BG          ImVec4(0.08f, 0.09f, 0.11f, 1.f)
#define COL_SIDEBAR     ImVec4(0.10f, 0.11f, 0.14f, 1.f)
#define COL_PANEL       ImVec4(0.11f, 0.12f, 0.15f, 1.f)
#define COL_CARD        ImVec4(0.14f, 0.16f, 0.20f, 1.f)
#define COL_BORDER      ImVec4(0.20f, 0.22f, 0.28f, 1.f)
#define COL_ACCENT      ImVec4(0.27f, 0.62f, 1.00f, 1.f)   // blue
#define COL_ACCENT_DIM  ImVec4(0.18f, 0.42f, 0.70f, 1.f)
#define COL_GREEN       ImVec4(0.22f, 0.80f, 0.50f, 1.f)
#define COL_ORANGE      ImVec4(1.00f, 0.65f, 0.20f, 1.f)
#define COL_RED         ImVec4(0.95f, 0.35f, 0.35f, 1.f)
#define COL_TEXT        ImVec4(0.88f, 0.90f, 0.93f, 1.f)
#define COL_TEXT_DIM    ImVec4(0.50f, 0.55f, 0.62f, 1.f)
#define COL_TEXT_MUTED  ImVec4(0.35f, 0.38f, 0.44f, 1.f)

static ImVec4 HexColor(float r, float g, float b, float a = 1.f) { return {r,g,b,a}; }

// ─────────────────────────────────────────────────────────────────────────────
// Small helpers
// ─────────────────────────────────────────────────────────────────────────────
static bool FileExists(const std::string& path)
{
    std::ifstream f(path);
    return f.good();
}

static bool DirectoryHasFiles(const std::string& path)
{
    try {
        if (!fs::exists(path)) return false;
        return !fs::is_empty(path);
    } catch (...) { return false; }
}

static void PushCardStyle()
{
    ImGui::PushStyleColor(ImGuiCol_ChildBg, COL_CARD);
}
static void PopCardStyle() { ImGui::PopStyleColor(); }

// ─────────────────────────────────────────────────────────────────────────────
// Constructor / destructor
// ─────────────────────────────────────────────────────────────────────────────
Application::Application()
    : m_window(nullptr)
    , m_compiling(false)
    , m_compilationSuccess(false)
    , m_showAboutWindow(false)
{
    memset(m_projectPath, 0, sizeof(m_projectPath));
}

Application::~Application()
{
    Shutdown();
}

// ─────────────────────────────────────────────────────────────────────────────
// Initialise
// ─────────────────────────────────────────────────────────────────────────────
bool Application::Initialize(int width, int height, const char* title)
{
    if (!glfwInit()) return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_window) { glfwTerminate(); return false; }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr;   // don't save layout

    ApplyModernTheme();

    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    m_logger.Log("ProjectBuilder v2.0 demarre");
    m_logger.Log("Selectionnez un dossier de projet pour commencer.");

    return true;
}

// ─────────────────────────────────────────────────────────────────────────────
// Theme
// ─────────────────────────────────────────────────────────────────────────────
void Application::ApplyModernTheme()
{
    ImGui::StyleColorsDark();
    ImGuiStyle& s = ImGui::GetStyle();

    // Geometry
    s.WindowRounding    = 8.f;
    s.ChildRounding     = 6.f;
    s.FrameRounding     = 5.f;
    s.GrabRounding      = 5.f;
    s.TabRounding       = 5.f;
    s.PopupRounding     = 6.f;
    s.ScrollbarRounding = 5.f;
    s.FramePadding      = {10.f, 6.f};
    s.ItemSpacing       = {8.f, 6.f};
    s.WindowPadding     = {14.f, 14.f};
    s.IndentSpacing     = 18.f;
    s.ScrollbarSize     = 10.f;
    s.GrabMinSize       = 8.f;
    s.WindowBorderSize  = 0.f;
    s.ChildBorderSize   = 1.f;
    s.FrameBorderSize   = 0.f;
    s.TabBorderSize     = 0.f;
    s.SeparatorTextBorderSize = 1.f;

    ImVec4* c = s.Colors;

    // Base
    c[ImGuiCol_WindowBg]            = COL_BG;
    c[ImGuiCol_ChildBg]             = COL_PANEL;
    c[ImGuiCol_PopupBg]             = ImVec4(0.12f,0.13f,0.17f,0.98f);
    c[ImGuiCol_Border]              = COL_BORDER;
    c[ImGuiCol_BorderShadow]        = ImVec4(0,0,0,0);

    // Frame / input
    c[ImGuiCol_FrameBg]             = ImVec4(0.16f,0.18f,0.23f,1.f);
    c[ImGuiCol_FrameBgHovered]      = ImVec4(0.20f,0.22f,0.28f,1.f);
    c[ImGuiCol_FrameBgActive]       = ImVec4(0.23f,0.26f,0.32f,1.f);

    // Title bar
    c[ImGuiCol_TitleBg]             = COL_SIDEBAR;
    c[ImGuiCol_TitleBgActive]       = COL_SIDEBAR;
    c[ImGuiCol_TitleBgCollapsed]    = COL_SIDEBAR;
    c[ImGuiCol_MenuBarBg]           = ImVec4(0.09f,0.10f,0.13f,1.f);

    // Scrollbar
    c[ImGuiCol_ScrollbarBg]         = ImVec4(0,0,0,0);
    c[ImGuiCol_ScrollbarGrab]       = ImVec4(0.25f,0.28f,0.35f,1.f);
    c[ImGuiCol_ScrollbarGrabHovered]= ImVec4(0.30f,0.34f,0.42f,1.f);
    c[ImGuiCol_ScrollbarGrabActive] = COL_ACCENT;

    // Check / slider / grab
    c[ImGuiCol_CheckMark]           = COL_ACCENT;
    c[ImGuiCol_SliderGrab]          = COL_ACCENT_DIM;
    c[ImGuiCol_SliderGrabActive]    = COL_ACCENT;

    // Buttons
    c[ImGuiCol_Button]              = ImVec4(0.18f,0.20f,0.26f,1.f);
    c[ImGuiCol_ButtonHovered]       = ImVec4(0.27f,0.62f,1.00f,0.22f);
    c[ImGuiCol_ButtonActive]        = COL_ACCENT_DIM;

    // Header (collapsible, selectable)
    c[ImGuiCol_Header]              = ImVec4(0.27f,0.62f,1.00f,0.18f);
    c[ImGuiCol_HeaderHovered]       = ImVec4(0.27f,0.62f,1.00f,0.28f);
    c[ImGuiCol_HeaderActive]        = ImVec4(0.27f,0.62f,1.00f,0.36f);

    // Separator
    c[ImGuiCol_Separator]           = COL_BORDER;
    c[ImGuiCol_SeparatorHovered]    = COL_ACCENT_DIM;
    c[ImGuiCol_SeparatorActive]     = COL_ACCENT;

    // Resize grip
    c[ImGuiCol_ResizeGrip]          = ImVec4(0,0,0,0);
    c[ImGuiCol_ResizeGripHovered]   = COL_ACCENT_DIM;
    c[ImGuiCol_ResizeGripActive]    = COL_ACCENT;

    // Tabs
    c[ImGuiCol_Tab]                 = ImVec4(0.13f,0.15f,0.19f,1.f);
    c[ImGuiCol_TabHovered]          = ImVec4(0.27f,0.62f,1.00f,0.28f);
    c[ImGuiCol_TabActive]           = ImVec4(0.20f,0.45f,0.80f,1.f);
    c[ImGuiCol_TabUnfocused]        = ImVec4(0.12f,0.14f,0.18f,1.f);
    c[ImGuiCol_TabUnfocusedActive]  = ImVec4(0.15f,0.35f,0.60f,1.f);

    // Text
    c[ImGuiCol_Text]                = COL_TEXT;
    c[ImGuiCol_TextDisabled]        = COL_TEXT_MUTED;

    // Plot
    c[ImGuiCol_PlotLines]           = COL_ACCENT;
    c[ImGuiCol_PlotLinesHovered]    = COL_ACCENT;
    c[ImGuiCol_PlotHistogram]       = COL_ACCENT;
    c[ImGuiCol_PlotHistogramHovered]= COL_ACCENT;

    // Drag-drop
    c[ImGuiCol_DragDropTarget]      = COL_ACCENT;

    // Nav
    c[ImGuiCol_NavHighlight]        = COL_ACCENT;
}

// ─────────────────────────────────────────────────────────────────────────────
// Run loop
// ─────────────────────────────────────────────────────────────────────────────
void Application::Run()
{
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        RenderUI();

        ImGui::Render();
        int dw, dh;
        glfwGetFramebufferSize(m_window, &dw, &dh);
        glViewport(0, 0, dw, dh);
        glClearColor(0.08f, 0.09f, 0.11f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(m_window);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Master UI
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderUI()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;

    // Full-screen dockspace-like layout using a background window
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(W, H));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("##root", nullptr,
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoNav |
        ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar(2);

    // ── Menu bar ──────────────────────────────────────────────────────────────
    float menuH = 0;
    if (ImGui::BeginMainMenuBar())
    {
        menuH = ImGui::GetWindowHeight();

        // Logo / title
        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::Text("  ProjectBuilder");
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::Spacing();

        if (ImGui::BeginMenu("Fichier"))
        {
            if (ImGui::MenuItem("Ouvrir un projet", "Ctrl+O"))
            {
                BROWSEINFO bi = {0};
                bi.lpszTitle = "Selectionner le dossier du projet";
                LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
                if (pidl)
                {
                    char path[MAX_PATH];
                    if (SHGetPathFromIDList(pidl, path))
                    {
                        strcpy_s(m_projectPath, sizeof(m_projectPath), path);
                        m_currentProject = m_analyzer.AnalyzeProject(m_projectPath);
                        m_compilationSuccess = false;
                        m_logger.Log("Projet charge: " + std::string(m_projectPath));
                        m_logger.Log("Type detecte: " + ProjectAnalyzer::ProjectTypeToString(m_currentProject.type));
                        m_logger.Log("Categorie: " + ProjectAnalyzer::ProjectTypeToCategory(m_currentProject.type));
                        m_logger.Log("Fichiers source: " + std::to_string(m_currentProject.sourceFiles.size()));
                    }
                    IMalloc* im = nullptr;
                    if (SUCCEEDED(SHGetMalloc(&im))) { im->Free(pidl); im->Release(); }
                }
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Quitter", "Alt+F4"))
                glfwSetWindowShouldClose(m_window, true);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Aide"))
        {
            if (ImGui::MenuItem("A propos de ProjectBuilder"))
                m_showAboutWindow = true;
            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    // ── Layout ────────────────────────────────────────────────────────────────
    float sidebarW = 280.f;
    float consoleH = 230.f;
    float bodyY    = menuH;
    float bodyH    = H - menuH - 24.f;  // 24 for status bar

    RenderSidebar(sidebarW);
    RenderMainPanel(sidebarW);
    RenderConsolePanel();
    RenderStatusBar();

    ImGui::End(); // ##root

    if (m_showAboutWindow)
        RenderAboutWindow();
}

// ─────────────────────────────────────────────────────────────────────────────
// Sidebar
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderSidebar(float sidebarW)
{
    ImGuiIO& io = ImGui::GetIO();
    float menuH = ImGui::GetFrameHeight();
    float H = io.DisplaySize.y;
    float consoleH = 230.f;
    float statusH  = 24.f;
    float bodyH    = H - menuH - consoleH - statusH;

    ImGui::SetNextWindowPos({0, menuH});
    ImGui::SetNextWindowSize({sidebarW, bodyH});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, COL_SIDEBAR);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0,0});
    ImGui::Begin("##sidebar", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar();

    // Header
    ImGui::Dummy(ImVec2(0, 8.f));
    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
    ImGui::TextUnformatted("EXPLORATEUR");
    ImGui::PopStyleColor();
    ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
    ImGui::Separator();
    ImGui::PopStyleColor();
    ImGui::Dummy(ImVec2(0, 6.f));

    // Project path card
    {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {12.f, 8.f});
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.13f,0.15f,0.19f,1.f));
        ImGui::BeginChild("##pathcard", {sidebarW - 24.f, 80.f}, true);
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("Dossier du projet");
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT);
        if (strlen(m_projectPath) > 0)
        {
            std::string disp = m_projectPath;
            if (disp.size() > 32) disp = "..." + disp.substr(disp.size() - 30);
            ImGui::TextWrapped("%s", disp.c_str());
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_MUTED);
            ImGui::TextUnformatted("Aucun projet ouvert");
            ImGui::PopStyleColor();
        }
        ImGui::PopStyleColor();

        ImGui::EndChild();
        ImGui::PopStyleVar();
    }

    ImGui::Dummy(ImVec2(0, 8.f));

    // Parcourir button
    float btnW = sidebarW - 24.f;
    ImGui::Indent(12.f);
    ImGui::PushStyleColor(ImGuiCol_Button, COL_ACCENT_DIM);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, COL_ACCENT);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, COL_ACCENT);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1,1,1,1));
    if (ImGui::Button("  Ouvrir un projet...", {btnW - 24.f, 32.f}))
    {
        BROWSEINFO bi = {0};
        bi.lpszTitle = "Selectionner le dossier du projet";
        LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
        if (pidl)
        {
            char path[MAX_PATH];
            if (SHGetPathFromIDList(pidl, path))
            {
                strcpy_s(m_projectPath, sizeof(m_projectPath), path);
                m_currentProject = m_analyzer.AnalyzeProject(m_projectPath);
                m_compilationSuccess = false;
                m_logger.Log("Projet charge: " + std::string(m_projectPath));
                m_logger.Log("Type detecte: " + ProjectAnalyzer::ProjectTypeToString(m_currentProject.type));
                if (!m_currentProject.sourceFiles.empty())
                    m_logger.Log("Fichiers source trouves: " + std::to_string(m_currentProject.sourceFiles.size()));
            }
            IMalloc* im = nullptr;
            if (SUCCEEDED(SHGetMalloc(&im))) { im->Free(pidl); im->Release(); }
        }
    }
    ImGui::PopStyleColor(4);
    ImGui::Unindent(12.f);
    ImGui::Dummy(ImVec2(0, 12.f));

    // Project info card
    if (strlen(m_projectPath) > 0 && m_currentProject.type != ProjectType::UNKNOWN)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("PROJET DETECTE");
        ImGui::PopStyleColor();
        ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, 8.f));

        ImGui::Indent(12.f);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, COL_CARD);
        ImGui::BeginChild("##infocard", {sidebarW - 24.f, 160.f}, true);
        ImGui::PopStyleColor();

        std::string icon = ProjectAnalyzer::GetLanguageIcon(m_currentProject.type);
        std::string category = ProjectAnalyzer::ProjectTypeToCategory(m_currentProject.type);
        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::Text("%s  %s", icon.c_str(), category.c_str());
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT);
        ImGui::TextWrapped("%s", ProjectAnalyzer::ProjectTypeToString(m_currentProject.type).c_str());
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Spacing();

        auto stat = [](const char* label, const std::string& val) {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::Text("%s", label);
            ImGui::PopStyleColor();
            ImGui::SameLine(90.f);
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT);
            ImGui::Text("%s", val.c_str());
            ImGui::PopStyleColor();
        };

        stat("Sources:", std::to_string(m_currentProject.sourceFiles.size()));
        if (!m_currentProject.headerFiles.empty())
            stat("Headers:", std::to_string(m_currentProject.headerFiles.size()));
        if (!m_currentProject.packageManager.empty())
            stat("Package:", m_currentProject.packageManager);
        if (m_currentProject.hasVirtualEnv)
            stat("Venv:", "detecte");

        ImGui::Spacing();
        if (m_compiling) {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_ORANGE);
            ImGui::TextUnformatted("  En cours...");
            ImGui::PopStyleColor();
        } else if (m_compilationSuccess) {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_GREEN);
            ImGui::TextUnformatted("  Pret a executer");
            ImGui::PopStyleColor();
        }

        ImGui::EndChild();
        ImGui::Unindent(12.f);
    }

    // Source files list
    if (!m_currentProject.sourceFiles.empty())
    {
        ImGui::Dummy(ImVec2(0, 12.f));
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("FICHIERS SOURCE");
        ImGui::PopStyleColor();
        ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, 8.f));

        float remaining = ImGui::GetContentRegionAvail().y - 8.f;
        if (remaining > 40.f)
        {
            ImGui::Indent(12.f);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0,0,0,0));
            ImGui::BeginChild("##files", {sidebarW - 24.f, remaining}, false);
            ImGui::PopStyleColor();

            for (const auto& file : m_currentProject.sourceFiles)
            {
                size_t pos = file.find_last_of("\\/");
                std::string fname = (pos != std::string::npos) ? file.substr(pos+1) : file;
                ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
                ImGui::TextUnformatted("  ");
                ImGui::SameLine();
                ImGui::PopStyleColor();
                ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT);
                ImGui::TextUnformatted(fname.c_str());
                ImGui::PopStyleColor();
                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("%s", file.c_str());
            }
            ImGui::EndChild();
            ImGui::Unindent(12.f);
        }
    }

    ImGui::PopStyleColor();
    ImGui::End();
}

// ─────────────────────────────────────────────────────────────────────────────
// Main panel (centre)
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderMainPanel(float sidebarW)
{
    ImGuiIO& io = ImGui::GetIO();
    float menuH = ImGui::GetFrameHeight();
    float H = io.DisplaySize.y;
    float W = io.DisplaySize.x;
    float consoleH = 230.f;
    float statusH  = 24.f;
    float bodyH    = H - menuH - consoleH - statusH;

    ImGui::SetNextWindowPos({sidebarW, menuH});
    ImGui::SetNextWindowSize({W - sidebarW, bodyH});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, COL_BG);
    ImGui::Begin("##main", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);

    float panelW = ImGui::GetContentRegionAvail().x;

    // Empty state
    if (strlen(m_projectPath) == 0)
    {
        float cy = ImGui::GetContentRegionAvail().y;
        ImGui::Dummy(ImVec2(0, cy * 0.28f));

        // Title
        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::Text("ProjectBuilder");
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("Compilez et executez n'importe quel projet en un clic");
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Spacing();

        // Language icons grid
        const char* langs[] = {
            "C / C++", "Java", "Python", "Node.js",
            "TypeScript", "C# / .NET", "Go", "Rust",
            "PHP", "Ruby", "Kotlin", "..."
        };
        float iconW = 120.f, iconH = 50.f, gapX = 12.f;
        int cols = (int)((panelW) / (iconW + gapX));
        if (cols < 1) cols = 1;
        int rows = ((int)(sizeof(langs)/sizeof(langs[0])) + cols - 1) / cols;
        float totalW = cols * iconW + (cols-1) * gapX;
        float startX = (panelW - totalW) * 0.5f;
        if (startX < 0) startX = 0;

        ImGui::Indent(startX);
        for (int i = 0; i < (int)(sizeof(langs)/sizeof(langs[0])); i++)
        {
            int col = i % cols;

            ImGui::PushStyleColor(ImGuiCol_ChildBg, COL_CARD);
            ImGui::PushStyleColor(ImGuiCol_Border, COL_BORDER);
            ImGui::BeginChild(("##lg" + std::to_string(i)).c_str(), {iconW, iconH}, true);
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::TextUnformatted(langs[i]);
            ImGui::PopStyleColor();
            ImGui::EndChild();
            ImGui::PopStyleColor(2);

            if (col < cols - 1) ImGui::SameLine(0, gapX);
        }
        ImGui::Unindent(startX);

        ImGui::Spacing(); ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_MUTED);
        ImGui::TextUnformatted("Cliquez sur 'Ouvrir un projet' dans la barre laterale");
        ImGui::PopStyleColor();

        ImGui::PopStyleColor();
        ImGui::End();
        return;
    }

    // Project loaded state - continue...
    ImGui::Spacing();
    std::string icon = ProjectAnalyzer::GetLanguageIcon(m_currentProject.type);
    std::string title = icon + "  " + ProjectAnalyzer::ProjectTypeToString(m_currentProject.type);
    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT);
    ImGui::Indent(16.f);
    ImGui::Text("%s", title.c_str());
    ImGui::Unindent(16.f);
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_MUTED);
    std::string sp = m_projectPath;
    size_t last = sp.find_last_of("\\/");
    if (last != std::string::npos) sp = sp.substr(last+1);
    ImGui::Text("   %s", sp.c_str());
    ImGui::PopStyleColor();

    ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
    ImGui::Separator();
    ImGui::PopStyleColor();
    ImGui::Spacing();

    // Action cards row
    float cardH = 110.f;
    float gap   = 12.f;
    float cardW = (panelW - gap * 2.f) / 2.f;

    // Compiler card
    {
        bool compiling = m_compiling.load();

        ImVec4 cardBg  = compiling
            ? ImVec4(0.20f, 0.16f, 0.10f, 1.f)
            : COL_CARD;
        ImVec4 borderC = compiling ? COL_ORANGE : COL_BORDER;

        ImGui::PushStyleColor(ImGuiCol_ChildBg, cardBg);
        ImGui::PushStyleColor(ImGuiCol_Border, borderC);
        ImGui::BeginChild("##compilecard", {cardW, cardH}, true);
        ImGui::PopStyleColor(2);

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("COMPILATION");
        ImGui::PopStyleColor();
        ImGui::Spacing();

        if (compiling)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_ORANGE);
            ImGui::TextUnformatted("  En cours, veuillez patienter...");
            ImGui::PopStyleColor();
        }
        else if (m_compilationSuccess)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_GREEN);
            ImGui::TextUnformatted("  Compilation reussie !");
            ImGui::PopStyleColor();
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::TextWrapped("Detecte: %s", ProjectAnalyzer::ProjectTypeToString(m_currentProject.type).c_str());
            ImGui::PopStyleColor();
        }

        ImGui::Spacing();

        if (!compiling)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.22f,0.50f,0.90f,1.f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.30f,0.60f,1.0f,1.f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, COL_ACCENT_DIM);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1,1,1,1));
            if (ImGui::Button("  Compiler", {cardW - 20.f, 30.f}))
                ExecuteCompile();
            ImGui::PopStyleColor(4);
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.30f,0.25f,0.15f,1.f));
            ImGui::PushStyleColor(ImGuiCol_Text, COL_ORANGE);
            ImGui::Button("  Compilation...", {cardW - 20.f, 30.f});
            ImGui::PopStyleColor(2);
        }

        ImGui::EndChild();
    }

    ImGui::SameLine(0, gap);

    // Executer card
    {
        bool canExec = CanExecute();
        bool compiling = m_compiling.load();

        ImVec4 cardBg  = (canExec && !compiling)
            ? ImVec4(0.12f, 0.20f, 0.14f, 1.f)
            : COL_CARD;
        ImVec4 borderC = (canExec && !compiling) ? COL_GREEN : COL_BORDER;

        ImGui::PushStyleColor(ImGuiCol_ChildBg, cardBg);
        ImGui::PushStyleColor(ImGuiCol_Border, borderC);
        ImGui::BeginChild("##runcard", {cardW, cardH}, true);
        ImGui::PopStyleColor(2);

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("EXECUTION");
        ImGui::PopStyleColor();
        ImGui::Spacing();

        if (canExec && !compiling)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_GREEN);
            ImGui::TextUnformatted("  Pret a executer");
            ImGui::PopStyleColor();
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::TextUnformatted("Compilez d'abord le projet");
            ImGui::PopStyleColor();
        }

        ImGui::Spacing();

        if (canExec && !compiling)
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f,0.60f,0.35f,1.f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f,0.75f,0.45f,1.f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.12f,0.48f,0.28f,1.f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1,1,1,1));
            if (ImGui::Button("  Executer", {cardW - 20.f, 30.f}))
                ExecuteProgram();
            ImGui::PopStyleColor(4);
        }
        else
        {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f,0.18f,0.23f,1.f));
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_MUTED);
            ImGui::Button("  Executer", {cardW - 20.f, 30.f});
            ImGui::PopStyleColor(2);
        }

        ImGui::EndChild();
    }

    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
    ImGui::Separator();
    ImGui::PopStyleColor();
    ImGui::Spacing();

    // Details section
    ImGui::Indent(12.f);
    if (ImGui::CollapsingHeader("  Details du projet", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Spacing();
        ImGui::Indent(12.f);

        ImGui::PushStyleColor(ImGuiCol_ChildBg, COL_CARD);
        ImGui::BeginChild("##details", {panelW - 28.f, 110.f}, true);
        ImGui::PopStyleColor();

        ImGui::Columns(2, "detcols", false);
        ImGui::SetColumnWidth(0, 160.f);

        auto row = [](const char* lbl, const std::string& val, ImVec4 vc = COL_TEXT) {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::TextUnformatted(lbl);
            ImGui::PopStyleColor();
            ImGui::NextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, vc);
            ImGui::TextUnformatted(val.c_str());
            ImGui::PopStyleColor();
            ImGui::NextColumn();
        };

        row("Langage:", ProjectAnalyzer::ProjectTypeToCategory(m_currentProject.type));
        row("Framework:", ProjectAnalyzer::ProjectTypeToString(m_currentProject.type));
        row("Fichiers source:", std::to_string(m_currentProject.sourceFiles.size()));
        if (!m_currentProject.headerFiles.empty())
            row("Headers:", std::to_string(m_currentProject.headerFiles.size()));
        if (!m_currentProject.packageManager.empty())
            row("Gestionnaire:", m_currentProject.packageManager);

        ImGui::Columns(1);
        ImGui::EndChild();
        ImGui::Unindent(12.f);
    }
    ImGui::Unindent(12.f);

    ImGui::Spacing();
    ImGui::Indent(12.f);
    if (!m_currentProject.sourceFiles.empty() &&
        ImGui::CollapsingHeader("  Commande generee"))
    {
        ImGui::Spacing();
        std::string cmd = m_analyzer.GenerateCompileCommand(m_currentProject);
        if (cmd.empty()) cmd = "(Aucune compilation necessaire)";

        ImGui::Indent(12.f);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.08f,0.09f,0.12f,1.f));
        ImGui::PushStyleColor(ImGuiCol_Border, COL_BORDER);
        ImGui::BeginChild("##cmd", {panelW - 28.f, 50.f}, true);
        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::TextWrapped("%s", cmd.c_str());
        ImGui::PopStyleColor();
        ImGui::EndChild();
        ImGui::PopStyleColor(2);
        ImGui::Unindent(12.f);
    }
    ImGui::Unindent(12.f);

    ImGui::PopStyleColor();
    ImGui::End();
}

// ─────────────────────────────────────────────────────────────────────────────
// Console panel
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderConsolePanel()
{
    ImGuiIO& io = ImGui::GetIO();
    float H = io.DisplaySize.y;
    float W = io.DisplaySize.x;
    float menuH = ImGui::GetFrameHeight();
    float consoleH = 230.f;
    float statusH  = 24.f;

    ImGui::SetNextWindowPos({0, H - consoleH - statusH});
    ImGui::SetNextWindowSize({W, consoleH});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f,0.08f,0.10f,1.f));
    ImGui::PushStyleColor(ImGuiCol_Border, COL_BORDER);
    ImGui::Begin("##console", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);

    // Header
    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
    ImGui::TextUnformatted("CONSOLE");
    ImGui::PopStyleColor();
    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 100.f);

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f,0.17f,0.22f,1.f));
    ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
    if (ImGui::SmallButton("Effacer"))
        m_logger.Clear();
    ImGui::PopStyleColor(2);

    ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
    ImGui::Separator();
    ImGui::PopStyleColor();

    // Log area
    float logH = ImGui::GetContentRegionAvail().y;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f,0.06f,0.08f,1.f));
    ImGui::BeginChild("##logarea", {0, logH}, false);
    ImGui::PopStyleColor();

    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.78f, 0.88f, 0.78f, 1.f));
    std::string log = m_logger.GetFullLog();
    if (!log.empty())
    {
        ImGui::TextUnformatted(log.c_str());
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 4.f)
            ImGui::SetScrollHereY(1.f);
    }
    ImGui::PopStyleColor();

    ImGui::EndChild();
    ImGui::PopStyleColor(2); // WindowBg + Border
    ImGui::End();
}

// ─────────────────────────────────────────────────────────────────────────────
// Status bar
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderStatusBar()
{
    ImGuiIO& io = ImGui::GetIO();
    float W = io.DisplaySize.x;
    float H = io.DisplaySize.y;
    float statusH = 24.f;

    ImGui::SetNextWindowPos({0, H - statusH});
    ImGui::SetNextWindowSize({W, statusH});
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.15f,0.35f,0.70f,1.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {8.f, 4.f});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
    ImGui::Begin("##statusbar", nullptr,
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoSavedSettings);
    ImGui::PopStyleVar(2);

    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1,1,1,0.9f));

    if (m_compiling)
    {
        ImGui::TextUnformatted("  Compilation en cours...");
    }
    else if (m_compilationSuccess)
    {
        ImGui::TextUnformatted("  Pret");
    }
    else if (strlen(m_projectPath) > 0)
    {
        if (m_currentProject.type == ProjectType::UNKNOWN)
            ImGui::TextUnformatted("  Aucun projet reconnu dans ce dossier");
        else
            ImGui::TextUnformatted("  Projet charge");
    }
    else
    {
        ImGui::TextUnformatted("  Bienvenue sur ProjectBuilder v2.0");
    }

    ImGui::SameLine(W - 160.f);
    ImGui::TextUnformatted("ProjectBuilder v2.0");

    ImGui::PopStyleColor();
    ImGui::PopStyleColor();
    ImGui::End();
}

// ─────────────────────────────────────────────────────────────────────────────
// About window
// ─────────────────────────────────────────────────────────────────────────────
void Application::RenderAboutWindow()
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f),
        ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500.f, 0.f));

    bool open = m_showAboutWindow.load();
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.12f,0.14f,0.18f,1.f));
    if (ImGui::Begin("A propos##about", &open,
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse))
    {
        ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
        ImGui::Text("ProjectBuilder  v2.0");
        ImGui::PopStyleColor();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("Outil de compilation et d'execution automatique de projets");
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("Langages et frameworks supportes:");
        ImGui::PopStyleColor();
        ImGui::Spacing();

        const char* langs[][2] = {
            {"C / C++",       "simple, Makefile, CMake"},
            {"Java",          "simple, Maven, Gradle, Spring Boot"},
            {"Python",        "simple, Django, Flask, FastAPI"},
            {"Node.js / JS",  "simple, Express, React, Vue, Angular, NestJS"},
            {"TypeScript",    "simple (tsc)"},
            {"C# / .NET",     "simple, .NET, ASP.NET Core"},
            {"Go",            "simple, modules"},
            {"Rust",          "Cargo"},
            {"PHP",           "simple, Laravel, Symfony"},
            {"Ruby",          "simple, Rails"},
            {"Kotlin",        "simple, Gradle"},
        };

        for (auto& l : langs)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, COL_ACCENT);
            ImGui::Text("  %s", l[0]);
            ImGui::PopStyleColor();
            ImGui::SameLine(140.f);
            ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
            ImGui::TextUnformatted(l[1]);
            ImGui::PopStyleColor();
        }

        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Separator, COL_BORDER);
        ImGui::Separator();
        ImGui::PopStyleColor();
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_Text, COL_TEXT_DIM);
        ImGui::TextUnformatted("Interface: Dear ImGui + GLFW + OpenGL 3.3");
        ImGui::PopStyleColor();
        ImGui::Spacing();

        float btnW = 100.f;
        ImGui::Indent((ImGui::GetContentRegionAvail().x - btnW) * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Button, COL_ACCENT_DIM);
        if (ImGui::Button("Fermer", {btnW, 0}))
            open = false;
        ImGui::PopStyleColor();
        ImGui::Unindent((ImGui::GetContentRegionAvail().x - btnW) * 0.5f);
    }
    ImGui::End();
    ImGui::PopStyleColor(); // WindowBg
    m_showAboutWindow = open;
}

// ─────────────────────────────────────────────────────────────────────────────
// Can execute?
// ─────────────────────────────────────────────────────────────────────────────
bool Application::CanExecute() const
{
    const std::string& p = m_currentProject.projectPath;
    switch (m_currentProject.type)
    {
        // Python / PHP / Ruby — interpreted, always runnable if files exist
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:
        case ProjectType::DJANGO_PROJECT:
        case ProjectType::PHP_SIMPLE:
        case ProjectType::RUBY_SIMPLE:
            return !m_currentProject.sourceFiles.empty();

        // Web frameworks — runnable after npm install (node_modules)
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
        case ProjectType::NODE_ANGULAR:
        case ProjectType::NODE_NESTJS:
        case ProjectType::TYPESCRIPT_SIMPLE:
            return DirectoryHasFiles(p + "\\node_modules");

        // Laravel / Symfony — vendor folder
        case ProjectType::PHP_LARAVEL:
        case ProjectType::PHP_SYMFONY:
            return DirectoryHasFiles(p + "\\vendor");

        // Ruby Rails — vendor/bundle or similar
        case ProjectType::RUBY_RAILS:
            return !m_currentProject.sourceFiles.empty();

        // Java simple — bin folder
        case ProjectType::JAVA_SIMPLE:
            return DirectoryHasFiles(p + "\\bin");

        // Maven
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::SPRING_BOOT:
            return DirectoryHasFiles(p + "\\target\\classes");

        // Gradle
        case ProjectType::GRADLE_PROJECT:
        case ProjectType::KOTLIN_GRADLE:
            return DirectoryHasFiles(p + "\\build\\classes");

        // Kotlin simple
        case ProjectType::KOTLIN_SIMPLE:
            return DirectoryHasFiles(p + "\\bin");

        // C / C++ exe
        case ProjectType::C_SIMPLE:
        case ProjectType::CPP_SIMPLE:
        case ProjectType::CPP_WITH_MAKEFILE:
        case ProjectType::CPP_WITH_CMAKE:
            return FileExists(m_analyzer.GetExecutablePath(m_currentProject));

        // C# / .NET
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:
            return DirectoryHasFiles(p + "\\bin") || DirectoryHasFiles(p + "\\obj");

        // Go — exe in project root
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE: {
            std::string exe = p + "\\" + m_currentProject.outputName + ".exe";
            return FileExists(exe);
        }

        // Rust — target/release
        case ProjectType::RUST_CARGO:
            return DirectoryHasFiles(p + "\\target\\release");

        default: {
            // For UNKNOWN projects, try to detect compiled output
            // Check for Maven/Gradle build output
            if (DirectoryHasFiles(p + "\\target\\classes") || 
                DirectoryHasFiles(p + "\\build\\classes") ||
                FileExists(m_analyzer.GetExecutablePath(m_currentProject))) {
                return true;
            }
            
            // Check for C++ executables
            std::string exe = p + "\\" + m_currentProject.outputName + ".exe";
            if (FileExists(exe)) return true;
            
            // Check for Java source files (can run with java -cp if compiled)
            if (!m_currentProject.sourceFiles.empty()) {
                // Check if there's a bin directory with compiled classes
                if (DirectoryHasFiles(p + "\\bin")) return true;
            }
            
            return false;
        }
    }
}

std::string Application::GetProjectStatusLabel() const
{
    if (m_compiling) return "Compilation en cours...";
    if (m_compilationSuccess) return "Pret a executer";
    if (strlen(m_projectPath) > 0 && m_currentProject.type != ProjectType::UNKNOWN) return "Projet charge";
    if (strlen(m_projectPath) > 0) return "Aucun projet reconnu";
    return "Aucun projet ouvert";
}

// ─────────────────────────────────────────────────────────────────────────────
// Compile  — BUG FIX: single shared atomic prevents double-launch
// ─────────────────────────────────────────────────────────────────────────────
void Application::ExecuteCompile()
{
    // ── Guard: if already compiling, do nothing ──────────────────────────────
    bool expected = false;
    if (!m_compiling.compare_exchange_strong(expected, true))
        return;  // already running, exit immediately

    m_compilationSuccess = false;

    // Python / interpreted — just install deps
    if (m_currentProject.type == ProjectType::PYTHON_SIMPLE ||
        m_currentProject.type == ProjectType::FLASK_PROJECT ||
        m_currentProject.type == ProjectType::FASTAPI_PROJECT ||
        m_currentProject.type == ProjectType::DJANGO_PROJECT)
    {
        std::string req = m_currentProject.projectPath + "\\requirements.txt";
        std::ifstream f(req);
        if (!f.good()) {
            m_logger.Log("Aucun requirements.txt - le projet Python est pret.");
            m_compilationSuccess = true;
            m_compiling = false;
            return;
        }
    }

    std::string command = m_analyzer.GenerateCompileCommand(m_currentProject);
    if (command.empty()) {
        m_logger.Log("Ce type de projet ne necessite pas de compilation.");
        m_compilationSuccess = true;
        m_compiling = false;
        return;
    }

    m_logger.Log(">>> " + command);
    const ProjectInfo info = m_currentProject; // copy for thread

    std::thread([this, command, info]()
    {
        // Run via cmd /c so shell commands (&&, if, etc.) work
        std::string fullCmd = "cmd /c \"" + command + " 2>&1\"";

        m_compiler.CompileProject(fullCmd, info.projectPath,
            [this](const std::string& out) {
                if (!out.empty()) {
                    std::string clean = out;
                    while (!clean.empty() && (clean.back() == '\n' || clean.back() == '\r'))
                        clean.pop_back();
                    if (!clean.empty()) m_logger.Log(clean);
                }
            });

        // Wait for compile thread to finish
        while (m_compiler.IsCompiling())
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // Check success
        bool success = CanExecute();

        if (success) {
            m_logger.LogSuccess("Compilation terminee avec succes !");
        } else {
            // Special cases for interpreted / package-manager projects
            switch (info.type) {
                case ProjectType::PYTHON_SIMPLE:
                case ProjectType::FLASK_PROJECT:
                case ProjectType::FASTAPI_PROJECT:
                case ProjectType::DJANGO_PROJECT:
                    m_logger.LogSuccess("Dependances installees.");
                    success = true;
                    break;
                case ProjectType::PHP_SIMPLE:
                case ProjectType::RUBY_SIMPLE:
                    m_logger.LogSuccess("Pret a executer.");
                    success = true;
                    break;
                default:
                    m_logger.LogError("Compilation echouee - verifiez les erreurs ci-dessus.");
                    break;
            }
        }

        m_compilationSuccess = success;
        m_compiling = false;  // ALWAYS reset — critical fix

    }).detach();
}

// ─────────────────────────────────────────────────────────────────────────────
// Execute
// ─────────────────────────────────────────────────────────────────────────────
void Application::ExecuteProgram()
{
    if (m_compiling) {
        m_logger.LogError("Compilation en cours, veuillez attendre.");
        return;
    }

    std::string exePath = m_analyzer.GetExecutablePath(m_currentProject);
    if (exePath.empty()) {
        m_logger.LogError("Impossible de determiner le programme a executer.");
        return;
    }

    m_logger.Log("Lancement: " + exePath);

    // Determine if this is a GUI/exe (just launch) or a terminal command
    bool isTerminalCmd =
        exePath.find("java ") == 0 ||
        exePath.find("python") == 0 ||
        exePath.find("node ") == 0 ||
        exePath.find("npm ") == 0 ||
        exePath.find("yarn ") == 0 ||
        exePath.find("pnpm ") == 0 ||
        exePath.find("cd ") == 0 ||
        exePath.find("php ") == 0 ||
        exePath.find("ruby ") == 0 ||
        exePath.find("dotnet ") == 0 ||
        exePath.find("rails ") == 0 ||
        exePath.find("symfony") != std::string::npos ||
        exePath.find("cargo ") == 0 ||
        exePath.find("uvicorn") != std::string::npos ||
        exePath.find("mvn ") == 0 ||
        exePath.find("gradle ") == 0;

    // Build batch wrapper
    std::string batch;
    batch += "@echo off\r\n";
    batch += "chcp 65001 >nul\r\n";
    batch += "title ProjectBuilder - Execution\r\n";
    batch += "echo ================================================\r\n";
    batch += "echo   ProjectBuilder - Execution du programme\r\n";
    batch += "echo ================================================\r\n";
    batch += "echo.\r\n";

    if (isTerminalCmd) {
        batch += exePath + "\r\n";
    } else {
        batch += "\"" + exePath + "\"\r\n";
    }

    batch += "echo.\r\n";
    batch += "echo ================================================\r\n";
    batch += "echo   Programme termine. Appuyez sur une touche.\r\n";
    batch += "echo ================================================\r\n";
    batch += "pause >nul\r\n";

    std::string batchPath = m_currentProject.projectPath + "\\~pb_run.bat";
    {
        std::ofstream bf(batchPath);
        if (!bf.is_open()) {
            m_logger.LogError("Impossible de creer le lanceur temporaire.");
            return;
        }
        bf << batch;
    }

    // Use cmd /c start to open a new console window
    std::string startCmd = "cmd /c start \"ProjectBuilder\" \"" + batchPath + "\"";
    system(startCmd.c_str());
    m_logger.LogSuccess("Programme lance dans un terminal.");

    // Cleanup after 60s
    std::string bp = batchPath;
    std::thread([bp]() {
        std::this_thread::sleep_for(std::chrono::seconds(60));
        std::remove(bp.c_str());
    }).detach();
}

// ─────────────────────────────────────────────────────────────────────────────
// Shutdown
// ─────────────────────────────────────────────────────────────────────────────
void Application::Shutdown()
{
    // Wait for compile to finish (max 5s)
    for (int i = 0; i < 50 && m_compiling; i++)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
        glfwTerminate();
    }
}
