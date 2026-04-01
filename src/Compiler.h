#ifndef COMPILER_H
#define COMPILER_H

#include <string>
#include <functional>
#include <thread>
#include <atomic>

class Compiler
{
public:
    Compiler();
    ~Compiler();
    
    using OutputCallback = std::function<void(const std::string&)>;
    
    bool CompileProject(const std::string& command, const std::string& workingDir, OutputCallback callback);
    void StopCompilation();
    bool IsCompiling() const { return m_isCompiling; }
    
private:
    std::atomic<bool> m_isCompiling;
    std::thread m_compileThread;
    void* m_pipe;
};

#endif