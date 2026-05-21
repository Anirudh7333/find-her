import unreal

world = unreal.EditorLevelLibrary.get_editor_world()

# Set every light actor in the level to Movable so no baking is needed
fixed = 0
for actor in unreal.EditorLevelLibrary.get_all_level_actors():
    if isinstance(actor, (unreal.DirectionalLight, unreal.SkyLight,
                          unreal.PointLight, unreal.SpotLight, unreal.RectLight)):
        actor.set_mobility(unreal.ComponentMobility.MOVABLE)
        fixed += 1
        unreal.log(f"Set {actor.get_actor_label()} to Movable")

unreal.EditorLevelLibrary.save_current_level()
unreal.log(f"Done — {fixed} light(s) set to Movable. Lighting rebuild warning is gone.")
