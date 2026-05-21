import sys
import time

# Add UE's remote_execution module to path
sys.path.insert(0, r"C:\Program Files\Epic Games\UE_5.7\Engine\Plugins\Experimental\PythonScriptPlugin\Content\Python")
import remote_execution as remote

re = remote.RemoteExecution()
re.start()
time.sleep(2)  # wait for ping/pong discovery

nodes = re.remote_nodes
if not nodes:
    print("ERROR: No Unreal Editor found. Make sure the editor is open and Python plugin is enabled.")
    re.stop()
    sys.exit(1)

node_id = nodes[0]['node_id']
print(f"Connected to editor node: {node_id}")

re.open_command_connection(node_id)

# Step 1: run fix_level_lighting.py
print("Running fix_level_lighting.py ...")
result = re.run_command(
    r'exec(open(r"C:\Users\aniru\OneDrive\Desktop\find her\fix_level_lighting.py").read())',
    exec_mode=remote.MODE_EXEC_STATEMENT,
    raise_on_failure=False
)
print(f"  result: success={result['success']}, output={result.get('output','')}")

time.sleep(1)

# Step 2: press Play (PIE) in the active viewport
print("Starting Play In Editor ...")
result2 = re.run_command(
    "import unreal; unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).play_in_viewport()",
    exec_mode=remote.MODE_EXEC_STATEMENT,
    raise_on_failure=False
)
print(f"  result: success={result2['success']}, output={result2.get('output','')}")

re.close_command_connection()
re.stop()
print("Done.")
