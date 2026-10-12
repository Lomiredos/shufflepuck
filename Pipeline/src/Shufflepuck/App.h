#pragma once

class App
{
public:
    App() { s_pApp = this; }
    static App& GetInstance() { return *s_pApp; }

private:
    inline static App* s_pApp = nullptr;
};

