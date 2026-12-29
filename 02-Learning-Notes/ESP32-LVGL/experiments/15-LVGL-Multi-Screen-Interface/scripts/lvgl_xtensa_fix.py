Import("env")

def skip_arm_assembly(env, node):
    print("[LVGL BUILD FIX] Excluding:", node.name)
    return None

env.AddBuildMiddleware(
    skip_arm_assembly,
    "*lv_blend_helium.S"
)

env.AddBuildMiddleware(
    skip_arm_assembly,
    "*lv_blend_neon.S"
)
