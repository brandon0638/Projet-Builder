#include "ProjectAnalyzer.h"
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <sstream>

namespace fs = std::filesystem;

ProjectAnalyzer::ProjectAnalyzer() {}
ProjectAnalyzer::~ProjectAnalyzer() {}

// ─────────────────────────────────────────────────────────────────────────────
// Static helpers for display
// ─────────────────────────────────────────────────────────────────────────────
std::string ProjectAnalyzer::ProjectTypeToString(ProjectType type)
{
    switch (type) {
        case ProjectType::C_SIMPLE:        return "C (simple)";
        case ProjectType::CPP_SIMPLE:      return "C++ (simple)";
        case ProjectType::CPP_WITH_MAKEFILE: return "C++ + Makefile";
        case ProjectType::CPP_WITH_CMAKE:  return "C++ + CMake";
        case ProjectType::JAVA_SIMPLE:     return "Java (simple)";
        case ProjectType::MAVEN_PROJECT:   return "Java + Maven";
        case ProjectType::GRADLE_PROJECT:  return "Java + Gradle";
        case ProjectType::SPRING_BOOT:     return "Java + Spring Boot";
        case ProjectType::PYTHON_SIMPLE:   return "Python (script)";
        case ProjectType::DJANGO_PROJECT:  return "Python + Django";
        case ProjectType::FLASK_PROJECT:   return "Python + Flask";
        case ProjectType::FASTAPI_PROJECT: return "Python + FastAPI";
        case ProjectType::NODE_SIMPLE:     return "Node.js (simple)";
        case ProjectType::NODE_EXPRESS:    return "Node.js + Express";
        case ProjectType::NODE_REACT:      return "React (Vite/CRA)";
        case ProjectType::NODE_VUE:        return "Vue.js";
        case ProjectType::NODE_ANGULAR:    return "Angular";
        case ProjectType::NODE_NESTJS:     return "NestJS";
        case ProjectType::TYPESCRIPT_SIMPLE: return "TypeScript";
        case ProjectType::CSHARP_SIMPLE:   return "C# (simple)";
        case ProjectType::DOTNET_PROJECT:  return "C# + .NET";
        case ProjectType::ASPNET_PROJECT:  return "ASP.NET Core";
        case ProjectType::GO_SIMPLE:       return "Go (simple)";
        case ProjectType::GO_MODULE:       return "Go + Modules";
        case ProjectType::RUST_CARGO:      return "Rust + Cargo";
        case ProjectType::PHP_SIMPLE:      return "PHP (simple)";
        case ProjectType::PHP_LARAVEL:     return "PHP + Laravel";
        case ProjectType::PHP_SYMFONY:     return "PHP + Symfony";
        case ProjectType::RUBY_SIMPLE:     return "Ruby (simple)";
        case ProjectType::RUBY_RAILS:      return "Ruby + Rails";
        case ProjectType::KOTLIN_SIMPLE:   return "Kotlin (simple)";
        case ProjectType::KOTLIN_GRADLE:   return "Kotlin + Gradle";
        default: return "Inconnu";
    }
}

std::string ProjectAnalyzer::ProjectTypeToCategory(ProjectType type)
{
    switch (type) {
        case ProjectType::C_SIMPLE:
        case ProjectType::CPP_SIMPLE:
        case ProjectType::CPP_WITH_MAKEFILE:
        case ProjectType::CPP_WITH_CMAKE:      return "C / C++";
        case ProjectType::JAVA_SIMPLE:
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::GRADLE_PROJECT:
        case ProjectType::SPRING_BOOT:         return "Java";
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::DJANGO_PROJECT:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:     return "Python";
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
        case ProjectType::NODE_ANGULAR:
        case ProjectType::NODE_NESTJS:
        case ProjectType::TYPESCRIPT_SIMPLE:   return "JS / TS";
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:      return "C#";
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE:           return "Go";
        case ProjectType::RUST_CARGO:          return "Rust";
        case ProjectType::PHP_SIMPLE:
        case ProjectType::PHP_LARAVEL:
        case ProjectType::PHP_SYMFONY:         return "PHP";
        case ProjectType::RUBY_SIMPLE:
        case ProjectType::RUBY_RAILS:          return "Ruby";
        case ProjectType::KOTLIN_SIMPLE:
        case ProjectType::KOTLIN_GRADLE:       return "Kotlin";
        default: return "Autre";
    }
}

std::string ProjectAnalyzer::GetLanguageIcon(ProjectType type)
{
    switch (type) {
        case ProjectType::C_SIMPLE:            return "[C]";
        case ProjectType::CPP_SIMPLE:
        case ProjectType::CPP_WITH_MAKEFILE:
        case ProjectType::CPP_WITH_CMAKE:      return "[C++]";
        case ProjectType::JAVA_SIMPLE:
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::GRADLE_PROJECT:
        case ProjectType::SPRING_BOOT:         return "[Java]";
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::DJANGO_PROJECT:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:     return "[Py]";
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:        return "[Node]";
        case ProjectType::NODE_REACT:          return "[React]";
        case ProjectType::NODE_VUE:            return "[Vue]";
        case ProjectType::NODE_ANGULAR:        return "[Ng]";
        case ProjectType::NODE_NESTJS:         return "[Nest]";
        case ProjectType::TYPESCRIPT_SIMPLE:   return "[TS]";
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:      return "[C#]";
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE:           return "[Go]";
        case ProjectType::RUST_CARGO:          return "[Rs]";
        case ProjectType::PHP_SIMPLE:
        case ProjectType::PHP_LARAVEL:
        case ProjectType::PHP_SYMFONY:         return "[PHP]";
        case ProjectType::RUBY_SIMPLE:
        case ProjectType::RUBY_RAILS:          return "[Rb]";
        case ProjectType::KOTLIN_SIMPLE:
        case ProjectType::KOTLIN_GRADLE:       return "[Kt]";
        default: return "[?]";
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Core analysis
// ─────────────────────────────────────────────────────────────────────────────
ProjectInfo ProjectAnalyzer::AnalyzeProject(const std::string& path)
{
    ProjectInfo info;
    info.projectPath = path;
    info.type = DetectProjectType(path);
    info.frameworks = DetectFrameworks(path, info.type);
    info.mainEntryPoint = DetectMainEntryPoint(path, info.type);

    switch (info.type) {
        case ProjectType::C_SIMPLE:
            info.sourceFiles = FindSourceFilesRecursive(path, "c");
            info.headerFiles = FindHeaderFilesRecursive(path);
            break;
        case ProjectType::CPP_SIMPLE:
        case ProjectType::CPP_WITH_MAKEFILE:
        case ProjectType::CPP_WITH_CMAKE:
            info.sourceFiles = FindSourceFilesRecursive(path, "cpp");
            info.headerFiles = FindHeaderFilesRecursive(path);
            break;
        case ProjectType::JAVA_SIMPLE:
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::GRADLE_PROJECT:
        case ProjectType::SPRING_BOOT:
            info.sourceFiles = FindSourceFilesRecursive(path, "java");
            break;
        case ProjectType::KOTLIN_SIMPLE:
        case ProjectType::KOTLIN_GRADLE:
            info.sourceFiles = FindSourceFilesRecursive(path, "kt");
            break;
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::DJANGO_PROJECT:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:
            info.sourceFiles = FindSourceFilesRecursive(path, "py");
            info.hasVirtualEnv = fs::exists(path + "\\venv") || fs::exists(path + "\\.venv");
            break;
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
        case ProjectType::NODE_ANGULAR:
        case ProjectType::NODE_NESTJS:
            info.sourceFiles = FindSourceFilesRecursive(path, "js");
            info.packageManager = fs::exists(path + "\\yarn.lock") ? "yarn" :
                                  fs::exists(path + "\\pnpm-lock.yaml") ? "pnpm" : "npm";
            break;
        case ProjectType::TYPESCRIPT_SIMPLE:
            info.sourceFiles = FindSourceFilesRecursive(path, "ts");
            info.packageManager = fs::exists(path + "\\yarn.lock") ? "yarn" : "npm";
            break;
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:
            info.sourceFiles = FindSourceFilesRecursive(path, "cs");
            break;
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE:
            info.sourceFiles = FindSourceFilesRecursive(path, "go");
            break;
        case ProjectType::RUST_CARGO:
            info.sourceFiles = FindSourceFilesRecursive(path, "rs");
            break;
        case ProjectType::PHP_SIMPLE:
        case ProjectType::PHP_LARAVEL:
        case ProjectType::PHP_SYMFONY:
            info.sourceFiles = FindSourceFilesRecursive(path, "php");
            break;
        case ProjectType::RUBY_SIMPLE:
        case ProjectType::RUBY_RAILS:
            info.sourceFiles = FindSourceFilesRecursive(path, "rb");
            break;
        default: break;
    }

    info.outputName = GenerateOutputName(path);
    return info;
}

// ─────────────────────────────────────────────────────────────────────────────
// Detection
// ─────────────────────────────────────────────────────────────────────────────
ProjectType ProjectAnalyzer::DetectProjectType(const std::string& path)
{
    // ── Rust ──
    if (FileExists(path, "Cargo.toml"))
        return ProjectType::RUST_CARGO;

    // ── Go ──
    if (FileExists(path, "go.mod"))
        return ProjectType::GO_MODULE;

    // ── C# / .NET ──
    try {
        for (const auto& e : fs::directory_iterator(path)) {
            std::string ext = e.path().extension().string();
            if (ext == ".csproj" || ext == ".sln") {
                // Check ASP.NET
                std::string fname = e.path().string();
                if (FileContainsText(fname, "Microsoft.AspNetCore") ||
                    FileExists(path, "appsettings.json"))
                    return ProjectType::ASPNET_PROJECT;
                return ProjectType::DOTNET_PROJECT;
            }
        }
    } catch (...) {}
    if (!FindSourceFilesRecursive(path, "cs").empty()) {
        if (FileExists(path, "appsettings.json"))
            return ProjectType::ASPNET_PROJECT;
        return ProjectType::CSHARP_SIMPLE;
    }

    // ── Node / TypeScript / JS frameworks ──
    if (FileExists(path, "package.json")) {
        std::string pkgPath = path + "\\package.json";
        std::ifstream f(pkgPath);
        std::string content((std::istreambuf_iterator<char>(f)), {});

        if (content.find("\"@angular/core\"") != std::string::npos)   return ProjectType::NODE_ANGULAR;
        if (content.find("\"@nestjs/core\"") != std::string::npos)    return ProjectType::NODE_NESTJS;
        if (content.find("\"react\"") != std::string::npos)           return ProjectType::NODE_REACT;
        if (content.find("\"vue\"") != std::string::npos)             return ProjectType::NODE_VUE;
        if (content.find("\"express\"") != std::string::npos)         return ProjectType::NODE_EXPRESS;

        // TypeScript project?
        if (FileExists(path, "tsconfig.json"))                         return ProjectType::TYPESCRIPT_SIMPLE;
        return ProjectType::NODE_SIMPLE;
    }

    // ── PHP frameworks ──
    if (FileExists(path, "composer.json")) {
        std::string cpath = path + "\\composer.json";
        std::ifstream f(cpath);
        std::string content((std::istreambuf_iterator<char>(f)), {});
        if (content.find("laravel/framework") != std::string::npos)   return ProjectType::PHP_LARAVEL;
        if (content.find("symfony/framework") != std::string::npos)   return ProjectType::PHP_SYMFONY;
    }
    if (!FindSourceFilesRecursive(path, "php").empty())                return ProjectType::PHP_SIMPLE;

    // ── Ruby ──
    if (FileExists(path, "Gemfile")) {
        std::string gpath = path + "\\Gemfile";
        std::ifstream f(gpath);
        std::string content((std::istreambuf_iterator<char>(f)), {});
        if (content.find("rails") != std::string::npos)               return ProjectType::RUBY_RAILS;
    }
    if (!FindSourceFilesRecursive(path, "rb").empty())                 return ProjectType::RUBY_SIMPLE;

    // ── Java / Kotlin ──
    if (FileExists(path, "pom.xml")) {
        std::string pomPath = path + "\\pom.xml";
        if (FileContainsText(pomPath, "spring-boot"))                  return ProjectType::SPRING_BOOT;
        return ProjectType::MAVEN_PROJECT;
    }
    if (FileExists(path, "build.gradle") || FileExists(path, "build.gradle.kts")) {
        std::string buildPath = path + "\\build.gradle";
        if (!FileExists(path, "build.gradle"))
            buildPath = path + "\\build.gradle.kts";

        std::ifstream f(buildPath);
        std::string content((std::istreambuf_iterator<char>(f)), {});
        if (content.find("org.jetbrains.kotlin") != std::string::npos) return ProjectType::KOTLIN_GRADLE;
        if (content.find("spring-boot") != std::string::npos)          return ProjectType::SPRING_BOOT;
        return ProjectType::GRADLE_PROJECT;
    }
    if (!FindSourceFilesRecursive(path, "kt").empty())                 return ProjectType::KOTLIN_SIMPLE;
    if (!FindSourceFilesRecursive(path, "java").empty())               return ProjectType::JAVA_SIMPLE;

    // ── Python ──
    if (FileExists(path, "manage.py"))                                 return ProjectType::DJANGO_PROJECT;
    {
        auto pyFiles = FindSourceFilesRecursive(path, "py");
        if (!pyFiles.empty()) {
            // Check requirements.txt or pyproject.toml
            std::string reqPath = path + "\\requirements.txt";
            std::ifstream f(reqPath);
            std::string content((std::istreambuf_iterator<char>(f)), {});
            if (content.find("django") != std::string::npos)          return ProjectType::DJANGO_PROJECT;
            if (content.find("flask") != std::string::npos)           return ProjectType::FLASK_PROJECT;
            if (content.find("fastapi") != std::string::npos)         return ProjectType::FASTAPI_PROJECT;
            // Check source files
            for (const auto& pf : pyFiles) {
                if (FileContainsText(pf, "from flask"))                return ProjectType::FLASK_PROJECT;
                if (FileContainsText(pf, "import flask"))              return ProjectType::FLASK_PROJECT;
                if (FileContainsText(pf, "fastapi"))                   return ProjectType::FASTAPI_PROJECT;
                if (FileContainsText(pf, "django"))                    return ProjectType::DJANGO_PROJECT;
            }
            return ProjectType::PYTHON_SIMPLE;
        }
    }

    // ── C / C++ ──
    if (FileExists(path, "Makefile") || FileExists(path, "makefile"))  return ProjectType::CPP_WITH_MAKEFILE;
    if (FileExists(path, "CMakeLists.txt"))                            return ProjectType::CPP_WITH_CMAKE;
    if (!FindSourceFilesRecursive(path, "cpp").empty())                return ProjectType::CPP_SIMPLE;
    if (!FindSourceFilesRecursive(path, "c").empty())                  return ProjectType::C_SIMPLE;

    return ProjectType::UNKNOWN;
}

std::vector<Framework> ProjectAnalyzer::DetectFrameworks(const std::string& path, ProjectType type)
{
    std::vector<Framework> frameworks;
    // Already encoded in ProjectType for most cases, but we can add version info later
    return frameworks;
}

std::string ProjectAnalyzer::DetectMainEntryPoint(const std::string& path, ProjectType type)
{
    // Common entry points by priority
    std::vector<std::string> candidates;

    switch (type) {
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_NESTJS:
            candidates = {"index.js","server.js","app.js","main.js","src\\index.js","src\\main.js"};
            break;
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
        case ProjectType::NODE_ANGULAR:
            return ""; // package.json scripts handle this
        case ProjectType::TYPESCRIPT_SIMPLE:
            candidates = {"src\\index.ts","src\\main.ts","index.ts","main.ts"};
            break;
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:
            candidates = {"main.py","app.py","run.py","server.py","__main__.py"};
            break;
        case ProjectType::DJANGO_PROJECT:
            return path + "\\manage.py";
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE:
            candidates = {"main.go","cmd\\main.go"};
            break;
        case ProjectType::PHP_SIMPLE:
            candidates = {"index.php","public\\index.php"};
            break;
        case ProjectType::RUBY_SIMPLE:
            candidates = {"main.rb","app.rb"};
            break;
        default: break;
    }

    for (const auto& c : candidates) {
        std::string full = path + "\\" + c;
        std::ifstream f(full);
        if (f.good()) return full;
    }
    return "";
}

// ─────────────────────────────────────────────────────────────────────────────
// Compile commands
// ─────────────────────────────────────────────────────────────────────────────
std::string ProjectAnalyzer::GenerateCompileCommand(const ProjectInfo& info)
{
    const std::string& p = info.projectPath;
    std::string pm = info.packageManager.empty() ? "npm" : info.packageManager;

    switch (info.type) {
        // ── C ──
        case ProjectType::C_SIMPLE: {
            std::string cmd = "gcc ";
            for (const auto& f : info.sourceFiles) cmd += "\"" + f + "\" ";
            cmd += "-o \"" + p + "\\" + info.outputName + ".exe\" -lm";
            if (!info.headerFiles.empty()) cmd += " -I\"" + p + "\"";
            return cmd;
        }

        // ── C++ ──
        case ProjectType::CPP_SIMPLE: {
            std::string cmd = "g++ -std=c++17 ";
            for (const auto& f : info.sourceFiles) cmd += "\"" + f + "\" ";
            cmd += "-o \"" + p + "\\" + info.outputName + ".exe\"";
            if (!info.headerFiles.empty()) cmd += " -I\"" + p + "\"";
            return cmd;
        }
        case ProjectType::CPP_WITH_MAKEFILE:
            return "make -C \"" + p + "\"";
        case ProjectType::CPP_WITH_CMAKE:
            return "cd \"" + p + "\" && if not exist build mkdir build && cd build && cmake .. -G \"MinGW Makefiles\" && cmake --build .";

        // ── Java ──
        case ProjectType::JAVA_SIMPLE: {
            std::string cp = FindJarDependencies(p);
            std::string cmd = "if not exist \"" + p + "\\bin\" mkdir \"" + p + "\\bin\" && ";
            cmd += "cd \"" + p + "\" && dir /s /b *.java > sources.txt && ";
            cmd += "javac -encoding UTF-8 ";
            if (!cp.empty()) cmd += "-cp \"" + cp + "\" ";
            cmd += "-d bin @sources.txt && del sources.txt";
            return cmd;
        }
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::SPRING_BOOT:
            return "cd \"" + p + "\" && mvn clean compile -q";
        case ProjectType::GRADLE_PROJECT:
            return "cd \"" + p + "\" && gradle build -q";

        // ── Kotlin ──
        case ProjectType::KOTLIN_SIMPLE: {
            std::string cmd = "if not exist \"" + p + "\\bin\" mkdir \"" + p + "\\bin\" && ";
            cmd += "cd \"" + p + "\" && ";
            cmd += "kotlinc ";
            for (const auto& f : info.sourceFiles) cmd += "\"" + f + "\" ";
            cmd += "-include-runtime -d \"" + p + "\\bin\\" + info.outputName + ".jar\"";
            return cmd;
        }
        case ProjectType::KOTLIN_GRADLE:
            return "cd \"" + p + "\" && gradle build -q";

        // ── Python ──
        // Python doesn't need compilation, but we can install deps
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::DJANGO_PROJECT:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT: {
            std::string reqFile = p + "\\requirements.txt";
            std::ifstream f(reqFile);
            if (f.good()) {
                std::string pip = "pip";
                if (fs::exists(p + "\\venv\\Scripts\\pip.exe"))      pip = "\"" + p + "\\venv\\Scripts\\pip.exe\"";
                else if (fs::exists(p + "\\.venv\\Scripts\\pip.exe")) pip = "\"" + p + "\\.venv\\Scripts\\pip.exe\"";
                return pip + " install -r \"" + reqFile + "\"";
            }
            return "echo Aucun requirements.txt trouve - rien a installer";
        }

        // ── Node.js ──
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
        case ProjectType::NODE_ANGULAR:
        case ProjectType::NODE_NESTJS:
            return "cd \"" + p + "\" && " + pm + " install";

        // ── TypeScript ──
        case ProjectType::TYPESCRIPT_SIMPLE:
            return "cd \"" + p + "\" && " + pm + " install && npx tsc";

        // ── C# / .NET ──
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:
            return "cd \"" + p + "\" && dotnet build";

        // ── Go ──
        case ProjectType::GO_SIMPLE:
            return "cd \"" + p + "\" && go build -o \"" + info.outputName + ".exe\" .";
        case ProjectType::GO_MODULE:
            return "cd \"" + p + "\" && go build -o \"" + info.outputName + ".exe\" ./...";

        // ── Rust ──
        case ProjectType::RUST_CARGO:
            return "cd \"" + p + "\" && cargo build --release";

        // ── PHP ──
        case ProjectType::PHP_LARAVEL:
        case ProjectType::PHP_SYMFONY:
            return "cd \"" + p + "\" && composer install";
        case ProjectType::PHP_SIMPLE:
            return "echo PHP est interprete - rien a compiler";

        // ── Ruby ──
        case ProjectType::RUBY_RAILS:
        case ProjectType::RUBY_SIMPLE: {
            std::string gemfile = p + "\\Gemfile";
            std::ifstream f(gemfile);
            if (f.good()) return "cd \"" + p + "\" && bundle install";
            return "echo Ruby est interprete - rien a installer";
        }

        default: {
            // Try to detect common build tools even for UNKNOWN projects
            const std::string& p = info.projectPath;
            
            // Check for Maven
            if (FileExists(p, "pom.xml")) {
                return "cd \"" + p + "\" && mvn clean compile -q";
            }
            
            // Check for Gradle
            if (FileExists(p, "build.gradle") || FileExists(p, "build.gradle.kts")) {
                return "cd \"" + p + "\" && gradle build";
            }
            
            // Check for Makefile
            if (FileExists(p, "Makefile") || FileExists(p, "makefile")) {
                return "make -C \"" + p + "\"";
            }
            
            // Check for CMakeLists.txt
            if (FileExists(p, "CMakeLists.txt")) {
                return "cd \"" + p + "\" && if not exist build mkdir build && cd build && cmake .. -G \"MinGW Makefiles\" && cmake --build .";
            }
            
            // Check for Go
            if (FileExists(p, "go.mod")) {
                return "cd \"" + p + "\" && go build";
            }
            
            // Check for .NET
            if (FileExists(p, "*.csproj")) {
                return "cd \"" + p + "\" && dotnet build";
            }
            
            // Fallback for C++ projects without recognized structure
            if (!info.sourceFiles.empty()) {
                std::string cmd = "g++ -std=c++17 ";
                for (const auto& f : info.sourceFiles) cmd += "\"" + f + "\" ";
                cmd += "-o \"" + p + "\\" + info.outputName + ".exe\"";
                if (!info.headerFiles.empty()) cmd += " -I\"" + p + "\"";
                return cmd;
            }
            
            return "";
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Executable path / run command
// ─────────────────────────────────────────────────────────────────────────────
std::string ProjectAnalyzer::GetExecutablePath(const ProjectInfo& info) const
{
    const std::string& p = info.projectPath;
    std::string pm = info.packageManager.empty() ? "npm" : info.packageManager;

    switch (info.type) {
        // ── C ──
        case ProjectType::C_SIMPLE:
            return p + "\\" + info.outputName + ".exe";

        // ── C++ ──
        case ProjectType::CPP_SIMPLE:
        case ProjectType::CPP_WITH_MAKEFILE:
        case ProjectType::CPP_WITH_CMAKE:
            return p + "\\" + info.outputName + ".exe";

        // ── Java ──
        case ProjectType::JAVA_SIMPLE: {
            std::string mc = GetJavaMainClass(info);
            if (mc.empty()) return "";
            std::string cp = FindJarDependencies(p);
            std::string binPath = p + "\\bin";
            std::string classpath = "\"" + binPath + "\"";
            if (!cp.empty()) classpath += ";\"" + cp + "\"";
            return "java -cp " + classpath + " " + mc;
        }
        case ProjectType::MAVEN_PROJECT:
        case ProjectType::SPRING_BOOT: {
            // Spring Boot: mvn spring-boot:run, else java -cp target/classes MainClass
            if (info.type == ProjectType::SPRING_BOOT)
                return "cd \"" + p + "\" && mvn spring-boot:run";
            std::string mc = GetJavaMainClass(info);
            std::string targetPath = p + "\\target\\classes";
            std::string cp = FindJarDependencies(p);
            std::string classpath = "\"" + targetPath + "\"";
            if (!cp.empty()) classpath += ";\"" + cp + "\"";
            if (!mc.empty()) return "java -cp " + classpath + " " + mc;
            return "cd \"" + p + "\" && mvn exec:java";
        }
        case ProjectType::GRADLE_PROJECT: {
            std::string mc = GetJavaMainClass(info);
            std::string buildPath = p + "\\build\\classes\\java\\main";
            std::string cp = FindJarDependencies(p);
            std::string classpath = "\"" + buildPath + "\"";
            if (!cp.empty()) classpath += ";\"" + cp + "\"";
            if (!mc.empty()) return "java -cp " + classpath + " " + mc;
            return "cd \"" + p + "\" && gradle run";
        }

        // ── Kotlin ──
        case ProjectType::KOTLIN_SIMPLE:
            return "java -jar \"" + p + "\\bin\\" + info.outputName + ".jar\"";
        case ProjectType::KOTLIN_GRADLE:
            return "cd \"" + p + "\" && gradle run";

        // ── Python ──
        case ProjectType::PYTHON_SIMPLE:
        case ProjectType::FLASK_PROJECT:
        case ProjectType::FASTAPI_PROJECT:
        case ProjectType::DJANGO_PROJECT: {
            std::string python = "python";
            if (fs::exists(p + "\\venv\\Scripts\\python.exe"))       python = "\"" + p + "\\venv\\Scripts\\python.exe\"";
            else if (fs::exists(p + "\\.venv\\Scripts\\python.exe")) python = "\"" + p + "\\.venv\\Scripts\\python.exe\"";

            if (info.type == ProjectType::DJANGO_PROJECT)
                return "cd \"" + p + "\" && " + python + " manage.py runserver";
            if (info.type == ProjectType::FLASK_PROJECT) {
                // Find the main flask file
                if (!info.mainEntryPoint.empty())
                    return "cd \"" + p + "\" && " + python + " \"" + info.mainEntryPoint + "\"";
                return "cd \"" + p + "\" && " + python + " -m flask run";
            }
            if (info.type == ProjectType::FASTAPI_PROJECT)
                return "cd \"" + p + "\" && uvicorn main:app --reload";

            // Simple: find main entry
            if (!info.mainEntryPoint.empty())
                return python + " \"" + info.mainEntryPoint + "\"";
            if (!info.sourceFiles.empty())
                return python + " \"" + info.sourceFiles[0] + "\"";
            return "";
        }

        // ── Node.js ──
        case ProjectType::NODE_SIMPLE:
        case ProjectType::NODE_EXPRESS:
        case ProjectType::NODE_NESTJS: {
            // Check package.json start script
            std::string pkgPath = p + "\\package.json";
            std::ifstream f(pkgPath);
            std::string content((std::istreambuf_iterator<char>(f)), {});
            if (content.find("\"start\"") != std::string::npos)
                return "cd \"" + p + "\" && " + pm + " start";
            if (!info.mainEntryPoint.empty())
                return "cd \"" + p + "\" && node \"" + info.mainEntryPoint + "\"";
            return "cd \"" + p + "\" && node index.js";
        }
        case ProjectType::NODE_REACT:
        case ProjectType::NODE_VUE:
            return "cd \"" + p + "\" && " + pm + " run dev";
        case ProjectType::NODE_ANGULAR:
            return "cd \"" + p + "\" && " + pm + " start";
        case ProjectType::TYPESCRIPT_SIMPLE:
            return "cd \"" + p + "\" && node dist/index.js";

        // ── C# / .NET ──
        case ProjectType::CSHARP_SIMPLE:
        case ProjectType::DOTNET_PROJECT:
        case ProjectType::ASPNET_PROJECT:
            return "cd \"" + p + "\" && dotnet run";

        // ── Go ──
        case ProjectType::GO_SIMPLE:
        case ProjectType::GO_MODULE:
            return p + "\\" + info.outputName + ".exe";

        // ── Rust ──
        case ProjectType::RUST_CARGO:
            return p + "\\target\\release\\" + info.outputName + ".exe";

        // ── PHP ──
        case ProjectType::PHP_LARAVEL:
            return "cd \"" + p + "\" && php artisan serve";
        case ProjectType::PHP_SYMFONY:
            return "cd \"" + p + "\" && symfony server:start";
        case ProjectType::PHP_SIMPLE: {
            if (!info.mainEntryPoint.empty())
                return "cd \"" + p + "\" && php \"" + info.mainEntryPoint + "\"";
            if (!info.sourceFiles.empty())
                return "cd \"" + p + "\" && php -S localhost:8000";
            return "";
        }

        // ── Ruby ──
        case ProjectType::RUBY_RAILS:
            return "cd \"" + p + "\" && rails server";
        case ProjectType::RUBY_SIMPLE: {
            if (!info.mainEntryPoint.empty())
                return "ruby \"" + info.mainEntryPoint + "\"";
            if (!info.sourceFiles.empty())
                return "ruby \"" + info.sourceFiles[0] + "\"";
            return "";
        }

        default: return "";
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Java helpers
// ─────────────────────────────────────────────────────────────────────────────
std::string ProjectAnalyzer::FindJarDependencies(const std::string& projectPath) const
{
    std::string classpath;
    std::vector<std::string> libDirs = {
        projectPath + "\\lib",
        projectPath + "\\libs",
        projectPath + "\\target\\lib",
        projectPath + "\\target\\dependency",
        projectPath + "\\WEB-INF\\lib",
    };
    std::string userHome;
    const char* env = std::getenv("USERPROFILE");
    if (env) userHome = env;
    if (!userHome.empty()) libDirs.push_back(userHome + "\\.m2\\repository");

    for (const auto& libDir : libDirs) {
        try {
            if (fs::exists(libDir) && fs::is_directory(libDir)) {
                for (const auto& entry : fs::recursive_directory_iterator(libDir)) {
                    if (entry.is_regular_file() && entry.path().extension() == ".jar") {
                        if (!classpath.empty()) classpath += ";";
                        classpath += entry.path().string();
                    }
                }
            }
        } catch (...) {}
    }
    return classpath;
}

std::string ProjectAnalyzer::GetJavaMainClass(const ProjectInfo& info) const
{
    for (const auto& file : info.sourceFiles) {
        std::ifstream src(file);
        if (!src.is_open()) continue;
        std::string content((std::istreambuf_iterator<char>(src)), {});

        if (content.find("public static void main") == std::string::npos &&
            content.find("static public void main") == std::string::npos)
            continue;

        size_t lastSlash = file.find_last_of("\\/");
        std::string filename = (lastSlash != std::string::npos) ? file.substr(lastSlash + 1) : file;
        size_t dotPos = filename.find_last_of('.');
        std::string mainClass = (dotPos != std::string::npos) ? filename.substr(0, dotPos) : filename;

        size_t packagePos = content.find("package ");
        if (packagePos != std::string::npos) {
            size_t endLine = content.find(';', packagePos);
            if (endLine != std::string::npos) {
                std::string pkg = content.substr(packagePos + 8, endLine - (packagePos + 8));
                // trim
                pkg.erase(0, pkg.find_first_not_of(" \t"));
                pkg.erase(pkg.find_last_not_of(" \t") + 1);
                if (!pkg.empty()) mainClass = pkg + "." + mainClass;
            }
        }
        return mainClass;
    }
    return "";
}

// ─────────────────────────────────────────────────────────────────────────────
// File system helpers
// ─────────────────────────────────────────────────────────────────────────────
bool ProjectAnalyzer::FileExists(const std::string& path, const std::string& filename)
{
    std::ifstream f(path + "\\" + filename);
    return f.good();
}

bool ProjectAnalyzer::FileContainsText(const std::string& filepath, const std::string& text)
{
    std::ifstream f(filepath);
    if (!f.is_open()) return false;
    std::string content((std::istreambuf_iterator<char>(f)), {});
    return content.find(text) != std::string::npos;
}

std::vector<std::string> ProjectAnalyzer::FindSourceFilesRecursive(const std::string& path, const std::string& ext)
{
    std::vector<std::string> files;
    try {
        // Folders to skip (build artifacts, caches)
        std::vector<std::string> skip = {
            "node_modules", ".git", "__pycache__", "venv", ".venv",
            "target", "build", "dist", ".gradle", ".idea", ".vs",
            "bin", "obj", "out", ".dart_tool", ".pub"
        };

        for (const auto& entry : fs::recursive_directory_iterator(path,
            fs::directory_options::skip_permission_denied))
        {
            // Skip unwanted folders
            bool shouldSkip = false;
            for (const auto& s : skip) {
                if (entry.path().string().find("\\" + s + "\\") != std::string::npos ||
                    entry.path().string().find("/" + s + "/") != std::string::npos) {
                    shouldSkip = true;
                    break;
                }
            }
            if (shouldSkip) continue;

            if (entry.is_regular_file()) {
                std::string fileExt = entry.path().extension().string();
                if (!fileExt.empty() && fileExt.substr(1) == ext)
                    files.push_back(entry.path().string());
            }
        }
    } catch (...) {}
    return files;
}

std::vector<std::string> ProjectAnalyzer::FindHeaderFilesRecursive(const std::string& path)
{
    std::vector<std::string> files;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(path,
            fs::directory_options::skip_permission_denied))
        {
            if (entry.is_regular_file()) {
                std::string ext = entry.path().extension().string();
                if (ext == ".h" || ext == ".hpp" || ext == ".hxx")
                    files.push_back(entry.path().string());
            }
        }
    } catch (...) {}
    return files;
}

std::string ProjectAnalyzer::GenerateOutputName(const std::string& path)
{
    size_t pos = path.find_last_of("\\/");
    return (pos != std::string::npos) ? path.substr(pos + 1) : "output";
}

std::vector<std::string> ProjectAnalyzer::ListDirectories(const std::string& path)
{
    std::vector<std::string> dirs;
    try {
        for (const auto& entry : fs::directory_iterator(path))
            if (entry.is_directory()) dirs.push_back(entry.path().string());
    } catch (...) {}
    return dirs;
}
