@echo off
setlocal enabledelayedexpansion

echo ================================================
echo   ProjectBuilder v2.0 - Compilation
echo ================================================
echo.

REM ── Chemins relatifs (depuis le dossier du projet) ──
set PROJECT_DIR=%~dp0
set PROJECT_DIR=%PROJECT_DIR:~0,-1%
set GLFW_DIR=%PROJECT_DIR%\glfw-3.4.bin.WIN64
set SRC_DIR=%PROJECT_DIR%\src
set IMGUI_DIR=%PROJECT_DIR%\imgui
set BUILD_DIR=%PROJECT_DIR%\build

REM ── Verifier g++ ──
where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERREUR] g++ introuvable dans le PATH.
    echo.
    echo  Solutions:
    echo   1. Installez MinGW-w64 depuis https://www.mingw-w64.org/
    echo   2. Ou via MSYS2: pacman -S mingw-w64-x86_64-gcc
    echo   3. Ajoutez le dossier bin de MinGW au PATH Windows.
    echo.
    pause
    exit /b 1
)

REM ── Verifier GLFW ──
if not exist "%GLFW_DIR%\include\GLFW\glfw3.h" (
    echo [ERREUR] GLFW non trouve dans: %GLFW_DIR%
    echo Assurez-vous que le dossier glfw-3.4.bin.WIN64 est present.
    echo.
    pause
    exit /b 1
)

echo Compilateur:
where g++
echo.
echo Dossier projet : %PROJECT_DIR%
echo.

REM ── Creer le dossier build ──
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

REM ── Nettoyer les anciens .o ──
if exist "%BUILD_DIR%\*.o" del /q "%BUILD_DIR%\*.o" >nul 2>nul

echo [1/11] glad.c...
g++ -c "%IMGUI_DIR%\src\glad.c" -o "%BUILD_DIR%\glad.o" -O2 ^
    -I"%IMGUI_DIR%\include"
if errorlevel 1 goto error

echo [2/11] imgui.cpp...
g++ -c "%IMGUI_DIR%\imgui.cpp" -o "%BUILD_DIR%\imgui.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends"
if errorlevel 1 goto error

echo [3/11] imgui_draw.cpp...
g++ -c "%IMGUI_DIR%\imgui_draw.cpp" -o "%BUILD_DIR%\imgui_draw.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends"
if errorlevel 1 goto error

echo [4/11] imgui_widgets.cpp...
g++ -c "%IMGUI_DIR%\imgui_widgets.cpp" -o "%BUILD_DIR%\imgui_widgets.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends"
if errorlevel 1 goto error

echo [5/11] imgui_tables.cpp...
g++ -c "%IMGUI_DIR%\imgui_tables.cpp" -o "%BUILD_DIR%\imgui_tables.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends"
if errorlevel 1 goto error

echo [6/11] imgui_impl_glfw.cpp...
g++ -c "%IMGUI_DIR%\backends\imgui_impl_glfw.cpp" -o "%BUILD_DIR%\imgui_impl_glfw.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends" -I"%GLFW_DIR%\include"
if errorlevel 1 goto error

echo [7/11] imgui_impl_opengl3.cpp...
g++ -c "%IMGUI_DIR%\backends\imgui_impl_opengl3.cpp" -o "%BUILD_DIR%\imgui_impl_opengl3.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\backends"
if errorlevel 1 goto error

echo [8/11] Logger.cpp...
g++ -c "%SRC_DIR%\Logger.cpp" -o "%BUILD_DIR%\Logger.o" -std=c++17 -O2
if errorlevel 1 goto error

echo [9/11] ProjectAnalyzer.cpp...
g++ -c "%SRC_DIR%\ProjectAnalyzer.cpp" -o "%BUILD_DIR%\ProjectAnalyzer.o" -std=c++17 -O2
if errorlevel 1 goto error

echo [10/11] Compiler.cpp + Application.cpp + main.cpp...
g++ -c "%SRC_DIR%\Compiler.cpp"    -o "%BUILD_DIR%\Compiler.o"    -std=c++17 -O2
if errorlevel 1 goto error

g++ -c "%SRC_DIR%\Application.cpp" -o "%BUILD_DIR%\Application.o" -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\include" -I"%IMGUI_DIR%\backends" ^
    -I"%GLFW_DIR%\include"
if errorlevel 1 goto error

g++ -c "%SRC_DIR%\main.cpp"        -o "%BUILD_DIR%\main.o"        -std=c++17 -O2 ^
    -I"%IMGUI_DIR%" -I"%IMGUI_DIR%\include" -I"%IMGUI_DIR%\backends" ^
    -I"%GLFW_DIR%\include"
if errorlevel 1 goto error

echo [11/11] Linkage...
g++ ^
    "%BUILD_DIR%\glad.o" ^
    "%BUILD_DIR%\imgui.o" ^
    "%BUILD_DIR%\imgui_draw.o" ^
    "%BUILD_DIR%\imgui_widgets.o" ^
    "%BUILD_DIR%\imgui_tables.o" ^
    "%BUILD_DIR%\imgui_impl_glfw.o" ^
    "%BUILD_DIR%\imgui_impl_opengl3.o" ^
    "%BUILD_DIR%\Logger.o" ^
    "%BUILD_DIR%\ProjectAnalyzer.o" ^
    "%BUILD_DIR%\Compiler.o" ^
    "%BUILD_DIR%\Application.o" ^
    "%BUILD_DIR%\main.o" ^
    -o "%BUILD_DIR%\ProjectBuilder.exe" ^
    -L"%GLFW_DIR%\lib-mingw-w64" ^
    -lglfw3 ^
    -lopengl32 ^
    -lgdi32 ^
    -lcomdlg32 ^
    -lole32 ^
    -luuid ^
    -static-libgcc ^
    -static-libstdc++ ^
    -mwindows

if errorlevel 1 goto error

echo.
echo ================================================
echo   Compilation reussie !
echo   Executable: build\ProjectBuilder.exe
echo ================================================
echo.
echo Copie de glfw3.dll si necessaire...
if not exist "%BUILD_DIR%\glfw3.dll" (
    copy /y "%GLFW_DIR%\lib-mingw-w64\glfw3.dll" "%BUILD_DIR%\" >nul
    echo Copie de glfw3.dll dans build\
)
echo.
echo Pour lancer: build\ProjectBuilder.exe
echo.
goto end

:error
echo.
echo ================================================
echo   ERREUR DE COMPILATION
echo   Verifiez les messages d'erreur ci-dessus.
echo ================================================
echo.

:end
pause
