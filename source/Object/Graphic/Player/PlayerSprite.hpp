#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/animated_sprite2d.hpp"

#include "../Physic/Data/PhysicData.hpp"

namespace godot {
    class PlayerSprite : public AnimatedSprite2D {
        GDCLASS(PlayerSprite,AnimatedSprite2D);
        private:
            const PhysicData * _data;

        protected:
            static void _bind_methods();

        public:
            void apply();
            
            void _process(double);


    };
}