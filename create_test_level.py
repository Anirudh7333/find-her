import unreal

# Create the Maps folder if it doesn't exist
maps_path = "/Game/Maps"
asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

# Create new level
level_path = "/Game/Maps/TestLevel"
unreal.EditorLevelLibrary.new_level(level_path)

# Add a large floor plane
floor = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.StaticMeshActor, unreal.Vector(0, 0, 0), unreal.Rotator(0, 0, 0))
floor_mesh = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Plane")
if floor and floor_mesh:
    floor.static_mesh_component.set_static_mesh(floor_mesh)
    floor.set_actor_scale3d(unreal.Vector(50, 50, 1))  # 50m x 50m
    floor.set_actor_label("Floor")

# Add Player Start
player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.PlayerStart, unreal.Vector(0, 0, 100), unreal.Rotator(0, 0, 0))
if player_start:
    player_start.set_actor_label("PlayerStart")

# Add Directional Light (sun)
dir_light = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.DirectionalLight, unreal.Vector(0, 0, 500), unreal.Rotator(-45, 45, 0))
if dir_light:
    dir_light.set_actor_label("SunLight")

# Add Sky Light
sky_light = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.SkyLight, unreal.Vector(0, 0, 500), unreal.Rotator(0, 0, 0))
if sky_light:
    sky_light.set_actor_label("SkyLight")

# Save the level
unreal.EditorLevelLibrary.save_current_level()

unreal.log("TestLevel created and saved to /Game/Maps/TestLevel")
unreal.log("Press Play to start!")
