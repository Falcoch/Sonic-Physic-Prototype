#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct")

# For reference:
# - CCFLAGS are compilation flags shared between C and C++
# - CFLAGS are for C-specific compilation flags
# - CXXFLAGS are for C++-specific compilation flags
# - CPPFLAGS are for pre-processor flags
# - CPPDEFINES are for pre-processor defines
# - LINKFLAGS are for linking flags

# tweak this if you want to use different folders, or more folders, to store your source code in.
env.Append(CPPPATH=["source"])
sources = [
        Glob("source/**.cpp"),
        Glob("source/Object/Physic/**.cpp"),
        Glob("source/Object/Physic/Data/**.cpp"),
        Glob("source/Object/Physic/Sensor/**.cpp"),
        Glob("source/Object/Physic/Player/**.cpp"),
        Glob("source/Object/Physic/Player/PhysicProfile/**.cpp")
    ]

if env["platform"] == "macos":
    library = env.SharedLibrary(
        "Project/bin/lib_physic.{}.{}.framework/lib_physic.{}.{}".format(
            env["platform"], env["target"], env["platform"], env["target"]
        ),
        source=sources,
    )
else:
    library = env.SharedLibrary(
        "Project/bin/lib_physic{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

Default(library)
