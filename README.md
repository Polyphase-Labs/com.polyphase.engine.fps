# com.polyphase.engine.fps

FPS framework for Polyphase. Builds the player/weapon/enemy/mission/menu
layer on top of **com.polyphase.engine.combat.core**.

> **Depends on** `com.polyphase.engine.combat.core ^1.0.0`, listed in
> both the manifest `dependencies` block and the `native.dependencies`
> array so the editor loads the combat core first.

## What's inside

| Layer | Module                                          | Purpose                                              |
| ----- | ----------------------------------------------- | ---------------------------------------------------- |
| C++   | `MissionRegistry`                               | Process-wide mission / objective registry            |
| C++   | `Fps_Lua`                                       | Binds the `FPS` global (mission API)                 |
| Lua   | `Scripts/FPSFramework.lua`                      | Bootstrap; pulls in all sub-modules                  |
| Lua   | `Scripts/FPSInput.lua`                          | Default input bindings + rebind helpers              |
| Lua   | `Scripts/WeaponArchetypes.lua`                  | Pistol / Rifle / BurstRifle / Shotgun / SMG / Sniper |
| Lua   | `Scripts/EnemyArchetypes.lua`                   | Grunt / Veteran / Sniper / Shotgunner / Heavy        |
| Lua   | `Scripts/Mission.lua`                           | `FPS.Mission.Define / Start / Progress / Complete`   |
| Lua   | `Scripts/StoryBrief.lua`                        | Mission brief; integrates with dialogue addon        |
| Lua   | reference: `Scripts/FPSPlayer.lua`              | Full first-person player runtime (reference)         |
| Lua   | reference: `Scripts/Weapon.lua`                 | Full weapon class (reference)                        |
| Lua   | reference: `Scripts/EnemyAI.lua`                | Navmesh-driven enemy AI                              |
| Lua   | reference: `Scripts/Menus/{Main,Pause,Settings}Menu.lua` | Menu controllers                            |

> **Heads-up on addon Lua paths.** The engine's node-script asset picker
> only scans `<Project>/Scripts/`. Lua files under an addon's `Scripts/`
> are loadable as *globals-only* helpers (which the framework files are)
> but not as node-attachable classes. The classes that ARE meant to be
> attached to Nodes are shipped *both* under the addon (as reference)
> *and* copied into the project's `Scripts/FPS/` tree so the editor can
> find them by name (`EnemyAI`, `MainMenu`, `PauseMenu`, `SettingsMenu`,
> plus `FrameworkPlayer` and `FrameworkWeapon`).

## Lua API surface: the `FPS` global

### Input

```lua
FPS.SetupDefaultInput()           -- registers Shoot1/2/3, Reload, NextWeapon,
                                  -- PrevWeapon, ZLockToggle, Interact, Sprint
FPS.Input.Rebind("Game", "Shoot1", {
    { type = "Mouse", button = Mouse.Left },
})
```

### Z-lock (for platforms / controllers without a right thumbstick)

```lua
FPS.IsZLockEnabled()              -- bool (from FPS.Settings.zLockEnabled)
FPS.ToggleZLock()                 -- flips the setting, clears target
FPS.SetZLockTarget(node) / FPS.GetZLockTarget()
```

The framework Player implementation periodically scans Nodes tagged
`Enemy` within 60 units of the camera and snaps the camera onto the
nearest one while z-lock is on.

### Settings (persisted via `FPS.Settings`)

```lua
FPS.GetSetting("masterVolume", 1.0)
FPS.SetSetting("zLockEnabled", true)
```

Built-in keys: `zLockEnabled`, `healthRegenEnabled`, `shieldRegenEnabled`,
`mouseSensitivity`, `lookSensitivity`, `masterVolume`, `musicVolume`,
`sfxVolume`, `invertY`. Emits `FPS.SettingChanged` on the SignalBus.

### Game state

```lua
FPS.GetGameState() / FPS.SetGameState("Menu" | "Playing" | "Paused" |
                                       "Loading" | "GameOver")
FPS.TogglePause()
```

Emits `FPS.GameStateChanged(newState, prevState)`.

### Missions

```lua
-- Author once
FPS.Mission.Define{
    id = "01_intro",
    title = "Welcome to the Job",
    brief = "Clear the warehouse and reach extraction.",
    completeOnAllObjectives = true,
    onStart    = function() ... end,
    onComplete = function() self.world:LoadScene("Level02") end,
    onFail     = function(reason) ... end,
    objectives = {
        { id = "kill_grunts", description = "Eliminate 5 grunts", target = 5 },
        { id = "reach_exit",  description = "Reach the extraction zone" },
        { id = "no_alarms",   description = "Avoid triggering alarms",
          optional = true },
    },
}

-- Drive at runtime
FPS.Mission.Start("01_intro")           -- fires story brief, activates objectives
FPS.Mission.Progress("kill_grunts", 1)
FPS.Mission.SetObjective("reach_exit", "Completed")
FPS.Mission.Complete()                  -- or Fail("reason")
FPS.Mission.AutoCountKillsOnObjective("kill_grunts", function(target)
    return target.archetype == "Grunt"
end)
```

Underlying primitives are also available directly via `FPS.*`:
`RegisterMission`, `StartMission`, `CompleteMission`, `FailMission`,
`SetObjectiveState`, `AddObjectiveProgress`, `AreAllObjectivesDone`,
`GetMission`, `ListMissions`.

### Story brief

```lua
FPS.StoryBrief.Show{
    title = "Mission Brief",
    text = "Clear the area.",
    speaker = "Command",
    duration = 8.0,
}
FPS.StoryBrief.Peek() / FPS.StoryBrief.Pop()
```

If `com.polyphase.system.character.dialogue.core` is installed, the
brief is also pushed into `Dialogue.SetGlobalString("MissionBriefText",
...)` so a dialogue widget can read it.

## Reference node-script classes

These are copied into the project's `Scripts/FPS/` tree by the demo and
are attachable from the editor:

- **`FrameworkPlayer`**: full reference player (vitals, 3 weapon
  slots, swap, input routing, z-lock).
- **`FrameworkWeapon`**: full reference weapon (fire solver wired to
  ray-test).
- **`EnemyAI`**: navmesh-driven AI with `World:FindNavPath`. Tunables:
  `moveSpeed`, `repathInterval`, `sightRange`, `attackRange`,
  `accuracy`, `shootInterval`, `reactionDelay`, `burstCount`,
  `weaponArchetype`, `targetTag`. States: `Idle` → `Patrol` → `Chase`
  → `Attack` → `Dead`.
- **`MainMenu`** / **`PauseMenu`** / **`SettingsMenu`**: Canvas
  controllers. Each expects child widgets named per its property block
  (`StartButton`, `OptionsButton`, …).

## SignalBus events emitted

`FPS.PlayerSpawned`, `FPS.WeaponSwapped`, `FPS.ZLockToggled`,
`FPS.ZLockChanged`, `FPS.GameStateChanged`, `FPS.SettingChanged`,
`FPS.StoryBrief.Shown`, `FPS.StoryBrief.Dismissed`, `Mission.Started`,
`Mission.ObjectiveProgressed`, `Mission.ObjectiveChanged`,
`Mission.Completed`, `Mission.Failed`, `Combat.Fired`, `Combat.Damaged`,
`Combat.Killed`, `Combat.Reloaded`, `Combat.EmptyClick`,
`Settings.Committed`, `Settings.Back`.

## Setup

1. Drop both addons under `<Project>/Packages/`.
2. **Editor → Tools → Addons → Reload Native Addons**.
3. **Editor → Tools → Addons → Regenerate Native Addon Dependencies**
   (one-time per project, so the shipped-build `AddonPlugins.cpp` knows
   about the new exports).
4. The demo project's `Scripts/Startup.lua` boots the framework:
   * registers default input bindings,
   * registers weapon archetypes,
   * loads `Assets/InputActions.oct` (project gameplay bindings),
   * parks the game state in `Menu`.
5. Build your scene: attach `FrameworkPlayer` (or your own player
   subclass), add Nodes tagged `Enemy` with `EnemyAI`, drop a `NavMesh3D`
   covering walkable space, and wire `MainMenu` / `PauseMenu` to a
   Canvas widget.

## Hot-reload safety

The `MissionRegistry` singleton clears on `OnUnload` so reloads don't
leave stale missions hanging. Lua state survives reload, so call
`FPS.SetupDefaultInput()` / `FPS.RegisterArchetypes()` again from
`Startup.lua` if you reload the editor between sessions.

## Versions

- `package.json` → `apiVersion: 4`
- `dependencies.com.polyphase.engine.combat.core` → `^1.0.0`
