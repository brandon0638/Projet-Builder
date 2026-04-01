#include "Application.h"

int main()
{
    Application app;
    
    if (!app.Initialize(1200, 800, "Project Builder"))
    {
        return -1;
    }
    
    app.Run();
    
    return 0;
}