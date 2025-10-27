#pragma once

#include "SensorBox.hpp"
#include "PhysicData.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_map.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_data.hpp"

namespace godot {
    class GroundPhysic {
        private:
            SensorBox * _sensors;
            PhysicData * _data;
            Node2D * _parent;
            uint16_t _control_lock_timer;

        protected:
            inline static const constexpr double SLOPE_FACTOR_NORMAL = 0.125f;

            inline static const constexpr double ACCELERATION_SPEED = 0.046875f;
            inline static const constexpr double DECELERATION_SPEED = 0.5f;
            inline static const constexpr double FRICTION_SPEED = 0.046875f;
            inline static const constexpr double TOP_SPEED = 6.0f;

            inline static const constexpr double JUMP_FORCE = 6.5f;

            inline static const constexpr double SLIPPING_FALLING = 46.0f;

        public:
            GroundPhysic() = delete;
            GroundPhysic(Node2D *, PhysicData *, SensorBox *);
   virtual ~GroundPhysic();

            const SensorBox & get_sensors() const;
            const PhysicData & get_data() const;

            virtual void apply(const Input &);

            void manage_sensor();

            void update_position();
            void update_ground_speed();

            void check_jumping(const Input &);
            void check_inputs(const Input &);
            void check_wall_sensor();
            void check_ground_sensor();
            void check_top_sensor();
            void check_falling_clipping();

            void set_ground_angle(float);

            static float get_tile_slope(const Vector2 &,TileMap *);
    };
}