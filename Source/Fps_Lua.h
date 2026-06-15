#pragma once

struct lua_State;

namespace polyphase
{
namespace fps
{

void BindFpsLua(lua_State* L);
void UnbindFpsLua();

} // namespace fps
} // namespace polyphase
