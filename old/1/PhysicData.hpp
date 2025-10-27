#pragma once

#include "../../../godot-cpp/include/godot_cpp/variant/vector2.hpp"

namespace godot {
    enum PhysicMode : int16_t {
        FLOOR = 0,
        RIGHT = -90,
        CEILLING = -180,
        LEFT = -270,
    };

    struct PhysicData {
        float ground_angle,ground_speed;
        bool grounded,jumping,can_jump;
        PhysicMode mode;
        Vector2 speed;  
        NodePath tileset;
    };
}