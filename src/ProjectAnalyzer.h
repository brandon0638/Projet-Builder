#ifndef PROJECTANALYZER_H
#define PROJECTANALYZER_H

#include <string>
#include <vector>

enum class ProjectType {
    UNKNOWN,
    // C / C++
    C_SIMPLE,
    CPP_SIMPLE,
    CPP_WITH_MAKEFILE,
    CPP_WITH_CMAKE,
    // Java
    JAVA_SIMPLE,
    MAVEN_PROJECT,
    GRADLE_PROJECT,
    SPRING_BOOT,
    // Python
    PYTHON_SIMPLE,
    DJANGO_PROJECT,
    FLASK_PROJECT,
    FASTAPI_PROJECT,
    // JavaScript / TypeScript / Node.js
    NODE_SIMPLE,
    NODE_EXPRESS,
    NODE_REACT,
    NODE_VUE,
    NODE_ANGULAR,
    NODE_NESTJS,
    TYPESCRIPT_SIMPLE,
    // C#
    CSHARP_SIMPLE,
    DOTNET_PROJECT,
    ASPNET_PROJECT,
    // Go
    GO_SIMPLE,
    GO_MODULE,
    // Rust
    RUST_CARGO,
    // PHP
    PHP_SIMPLE,
    PHP_LARAVEL,
    PHP_SYMFONY,
    // Ruby
    RUBY_SIMPLE,
    RUBY_RAILS,
    // Kotlin
    KOTLIN_SIMPLE,
    KOTLIN_GRADLE,
};

struct Framework {
    std::string name;
    std::string version;
    bool detected = false;
};

struct ProjectInfo {
    ProjectType type;
    std::string projectPath;
    std::vector<std::string> sourceFiles;
    std::vector<std::string> headerFiles;
    std::string outputName;
    bool hasSubdirectories;
    std::vector<Framework> frameworks;
    std::string mainEntryPoint;  // main file detected
    std::string packageManager;  // npm, pip, cargo, etc.
    bool hasVirtualEnv = false;

    ProjectInfo() : type(ProjectType::UNKNOWN), hasSubdirectories(false) {}
};

// Category for display
enum class LangCategory {
    ALL, CPP_C, JAVA, PYTHON, JS_TS, CSHARP, GO, RUST, PHP, RUBY, KOTLIN, OTHER
};

class ProjectAnalyzer
{
public:
    ProjectAnalyzer();
    ~ProjectAnalyzer();

    ProjectInfo AnalyzeProject(const std::string& path);
    std::string GenerateCompileCommand(const ProjectInfo& info);
    std::string GetExecutablePath(const ProjectInfo& info) const;
    std::string GetJavaMainClass(const ProjectInfo& info) const;
    std::string FindJarDependencies(const std::string& projectPath) const;

    static std::string ProjectTypeToString(ProjectType type);
    static std::string ProjectTypeToCategory(ProjectType type);
    static std::string GetLanguageIcon(ProjectType type);

private:
    ProjectType DetectProjectType(const std::string& path);
    std::vector<Framework> DetectFrameworks(const std::string& path, ProjectType type);
    std::string DetectMainEntryPoint(const std::string& path, ProjectType type);
    bool FileContainsText(const std::string& filepath, const std::string& text);
    bool FileExists(const std::string& path, const std::string& filename);

    std::vector<std::string> FindSourceFilesRecursive(const std::string& path, const std::string& extension);
    std::vector<std::string> FindHeaderFilesRecursive(const std::string& path);
    std::string GenerateOutputName(const std::string& path);
    std::vector<std::string> ListDirectories(const std::string& path);
};

#endif
