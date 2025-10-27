#pragma once

#include "../../../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"
#include "../../Data/PhysicData.hpp"

namespace godot {
    class PhysicProfile {
        public:
            virtual void apply(const Input &,double dt) = 0;
    };
}