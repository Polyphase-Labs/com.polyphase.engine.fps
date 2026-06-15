/**
 * @file ComPolyphaseEngineFps.cpp
 * @brief Native addon: com.polyphase.engine.fps
 *
 * Builds the first-person shooter framework on top of:
 *   • com.polyphase.engine.combat.core      — vitals, fire solver, damage
 *   • com.polyphase.system.rpg.mission.core — mission runtime + MissionAsset
 *
 * This addon binds an FPS Lua surface (currently thin — back-compat
 * aliases over Mission.*) and bootstraps the FPS Lua framework
 * (input bindings, player/weapon/enemy archetypes, menus, save).
 */

#include "Plugins/PolyphasePluginAPI.h"
#include "Plugins/PolyphaseEngineAPI.h"

#include "Fps_Lua.h"
#include "ScriptUtils.h"

static PolyphaseEngineAPI* sEngineAPI = nullptr;

static int OnLoad(PolyphaseEngineAPI* api)
{
    sEngineAPI = api;
    if (api != nullptr && api->LogDebug != nullptr)
    {
        api->LogDebug("com.polyphase.engine.fps loaded (Input / Player / Enemies / Menus / Save).");
    }
    return 0;
}

static void OnUnload()
{
    polyphase::fps::UnbindFpsLua();
    if (sEngineAPI != nullptr && sEngineAPI->LogDebug != nullptr)
    {
        sEngineAPI->LogDebug("com.polyphase.engine.fps unloaded.");
    }
    sEngineAPI = nullptr;
}

static void RegisterTypes(void* /*nodeFactory*/) {}

static void RegisterScriptFuncs(lua_State* L)
{
    polyphase::fps::BindFpsLua(L);

    // We DON'T RunScript the FPSFramework Lua here. The engine's
    // GetClassNameFromFileName mangles dotted package paths
    // ("Packages/com.polyphase.engine.fps/FPSFramework" → className
    // "com.polyphase.engine") so the post-RunScript class-table
    // lookup fails and prints a warning for every helper. Project-side
    // Register nodes load the helpers via Script.Load("FPS/Framework/X"),
    // which extracts cleanly to the basename.
}

#if EDITOR
static void RegisterEditorUI(EditorUIHooks* /*hooks*/, uint64_t /*hookId*/) {}
#endif

static int FillDesc(PolyphasePluginDesc* desc)
{
    desc->apiVersion = OCTAVE_PLUGIN_API_VERSION;
    desc->pluginName = "com.polyphase.engine.fps";
    desc->pluginVersion = "1.0.0";
    desc->OnLoad = OnLoad;
    desc->OnUnload = OnUnload;
    desc->RegisterTypes = RegisterTypes;
    desc->RegisterScriptFuncs = RegisterScriptFuncs;
#if EDITOR
    desc->RegisterEditorUI = RegisterEditorUI;
#else
    desc->RegisterEditorUI = nullptr;
#endif
    desc->OnEditorPreInit = nullptr;
    desc->OnEditorReady = nullptr;
    desc->Tick = nullptr;
    desc->TickEditor = nullptr;
    return 0;
}

#if EDITOR
extern "C" OCTAVE_PLUGIN_API int PolyphasePlugin_GetDesc(PolyphasePluginDesc* desc)
{
    return FillDesc(desc);
}
#else
extern "C" int PolyphasePlugin_GetDesc_com_polyphase_engine_fps(PolyphasePluginDesc* desc)
{
    return FillDesc(desc);
}
#endif
