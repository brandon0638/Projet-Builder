#include "Compiler.h"
#include <cstdio>
#include <array>
#include <windows.h>  // Ajouté pour SetCurrentDirectoryA

Compiler::Compiler() : m_isCompiling(false), m_pipe(nullptr)
{
}

Compiler::~Compiler()
{
    StopCompilation();
}

bool Compiler::CompileProject(const std::string& command, const std::string& workingDir, OutputCallback callback)
{
    if (m_isCompiling)
    {
        return false;
    }
    
    // Join any previous compilation thread before starting a new one
    if (m_compileThread.joinable())
    {
        m_compileThread.join();
    }
    
    m_isCompiling = true;
    
    m_compileThread = std::thread([this, command, workingDir, callback]() {
        // Changer le répertoire de travail
        SetCurrentDirectoryA(workingDir.c_str());
        
        // Lancer la commande
        FILE* pipe = _popen(command.c_str(), "r");
        
        if (pipe)
        {
            std::array<char, 256> buffer;
            while (fgets(buffer.data(), buffer.size(), pipe) != nullptr)
            {
                if (callback)
                {
                    callback(std::string(buffer.data()));
                }
            }
            _pclose(pipe);
        }
        
        if (callback)
        {
            callback("Compilation terminee.\n");
        }
        
        m_isCompiling = false;
    });
    
    return true;
}

void Compiler::StopCompilation()
{
    if (m_isCompiling)
    {
        m_isCompiling = false;
    }
    
    if (m_compileThread.joinable())
    {
        m_compileThread.join();  // Wait for thread to finish properly
    }
}