#include "TouchMode.h"
#include "../framework.h"
#include "../dllmain.h"
#include "../Logger.h"
#include "HooksShared.h"

typedef void(*SwitchInputDeviceFn)(void*);

void TouchMode::Initialize()
{
    if (g_pEnv->Offsets.TouchInput)
    {
        switchInputDeviceToTouchScreen = GetFunctionAddress(g_pEnv->Offsets.TouchInput);
    }
    if (g_pEnv->Offsets.KeyboardMouseInput)
    {
        switchInputDeviceToKeyboardMouse = GetFunctionAddress(g_pEnv->Offsets.KeyboardMouseInput);
    }
}

void TouchMode::OnUpdate()
{
    this->m_lastState = g_pEnv->TouchMode;
    auto switchInput = (SwitchInputDeviceFn)(this->m_lastState ? switchInputDeviceToTouchScreen : switchInputDeviceToKeyboardMouse);
    if (switchInput)
    {
        __try
        {
            switchInput(nullptr);
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            // Ignore exceptions
        }
    }
}

bool TouchMode::IsEnabled()
{
    return this->m_lastState != g_pEnv->TouchMode;
}
