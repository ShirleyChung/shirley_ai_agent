import os

env = Environment(
    CXXFLAGS=["-std=c++17", "-Wall", "-Wextra", "-pedantic"],
)

build_dir = "build_scons"
env.VariantDir(build_dir, "src", duplicate=0)

binary = env.Program(
    target=os.path.join(build_dir, "shirley_ai_agent"),
    source=[os.path.join(build_dir, "main.cpp")],
)

Default(binary)
