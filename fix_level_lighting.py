import unreal

# Must be run BEFORE pressing Play (not during PIE)

actor_sub = unreal.EditorActorSubsystem()
level_sub = unreal.LevelEditorSubsystem()
world     = unreal.UnrealEditorSubsystem().get_editor_world()

def has_actor(cls):
    return any(isinstance(a, cls) for a in actor_sub.get_all_level_actors())

def set_movable(actor):
    root = actor.get_component_by_class(unreal.SceneComponent)
    if root:
        root.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)

# ── 1. Fix existing lights → Movable ────────────────────────────────────────
fixed = 0
for actor in actor_sub.get_all_level_actors():
    if isinstance(actor, unreal.DirectionalLight):
        set_movable(actor)
        comp = actor.get_component_by_class(unreal.DirectionalLightComponent)
        if comp:
            comp.set_editor_property("intensity", 10.0)
            comp.set_editor_property("light_color", unreal.LinearColor(1, 0.95, 0.8, 1))
            comp.set_editor_property("cast_shadows", True)
        fixed += 1
        unreal.log(f"  DirectionalLight → Movable")
    elif isinstance(actor, unreal.SkyLight):
        set_movable(actor)
        comp = actor.get_component_by_class(unreal.SkyLightComponent)
        if comp:
            comp.set_editor_property("real_time_capture", True)
            comp.set_editor_property("intensity", 1.5)
        fixed += 1
        unreal.log(f"  SkyLight → Movable + RealTimeCapture")
    elif isinstance(actor, (unreal.PointLight, unreal.SpotLight, unreal.RectLight)):
        set_movable(actor)
        fixed += 1

unreal.log(f"{fixed} light(s) set to Movable")

# ── 2. Add SkyAtmosphere if missing ─────────────────────────────────────────
if not has_actor(unreal.SkyAtmosphere):
    a = actor_sub.spawn_actor_from_class(
        unreal.SkyAtmosphere, unreal.Vector(0,0,0), unreal.Rotator(0,0,0))
    if a:
        a.set_actor_label("SkyAtmosphere")
        unreal.log("Added SkyAtmosphere → blue sky visible")

# ── 3. Add HeightFog if missing ──────────────────────────────────────────────
if not has_actor(unreal.ExponentialHeightFog):
    a = actor_sub.spawn_actor_from_class(
        unreal.ExponentialHeightFog, unreal.Vector(0,0,0), unreal.Rotator(0,0,0))
    if a:
        a.set_actor_label("HeightFog")
        unreal.log("Added ExponentialHeightFog")

# ── 4. Set World Settings game mode ─────────────────────────────────────────
ws = world.get_world_settings()
gm = unreal.load_class(None, "/Script/FindHer.FindHerGameMode")
if gm:
    ws.set_editor_property("default_game_mode", gm)
    unreal.log("World Settings → FindHerGameMode  (character + camera will spawn)")
else:
    unreal.log_warning("FindHerGameMode not found — rebuild the project first")

# ── 5. Save ──────────────────────────────────────────────────────────────────
level_sub.save_current_level()
unreal.log("Level saved.  Now press Play — you should see a blue sky and be able to move.")
