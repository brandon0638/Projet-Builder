#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include <atomic>
#include <mutex>
#include "ProjectAnalyzer.h"
#include "Compiler.h"
#include "Logger.h"


struct GLFWwindow;

class Application
{
public:
    Application();
    ~Application();

    bool Initialize(int width, int height, const char* title);
    void Run();
    void Shutdown();

private:
    GLFWwindow* m_window;
    ProjectAnalyzer m_analyzer;
    Compiler m_compiler;
    Logger m_logger;
    ProjectInfo m_currentProject;

    // State flags  – all atomic to avoid races between UI thread and compile thread
    std::atomic<bool> m_compiling;
    std::atomic<bool> m_compilationSuccess;
    std::atomic<bool> m_showAboutWindow;
    

    char m_projectPath[1024];

    // UI helpers
    void ApplyModernTheme();
    void RenderUI();
    void RenderSidebar(float sidebarW);
    void RenderMainPanel(float sidebarW);
    void RenderConsolePanel();
    void RenderStatusBar();
    void RenderAboutWindow();

    // Actions
    void ExecuteCompile();
    void ExecuteProgram();

    // Utilities
    bool CanExecute() const;
    std::string GetProjectStatusLabel() const;
    
};

#endif
