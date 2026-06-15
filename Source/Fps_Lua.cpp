#include "Fps_Lua.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

namespace polyphase
{
namespace fps
{

// The FPS Lua surface is now thin — the mission machinery moved into
// com.polyphase.system.rpg.mission.core, which binds the global
// `Mission` table. The actual back-compat aliasing (FPS.RegisterMission
// = Mission.Register, FPS.Mission = Mission, etc.) happens in
// FPSFramework.lua, which runs AFTER Mission.lua has wrapped the
// native bindings with their Lua sugar. Doing it from C++ here would
// freeze the function pointer at the unwrapped C binding.
void BindFpsLua(lua_State* L)
{
    if (L == nullptr) return;

    // Create the FPS global as an empty table — FPSFramework.lua and
    // the project Startup.lua fill in the rest.
    lua_newtable(L);
    lua_setglobal(L, "FPS");
}

void UnbindFpsLua()
{
    // Mission registries live in mission.core's OnUnload now; nothing
    // to clear here.
}

} // namespace fps
} // namespace polyphase
