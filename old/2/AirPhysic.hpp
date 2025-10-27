#pragma once

#include "../../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"
#include "../../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"

#include "../Data/PhysicData.hpp"
#include "../Sensor/HorizontalSensorBox.hpp"
#include "../Sensor/VerticalSensorBox.hpp"

namespace godot {
    class AirPhysic {
        private:
            Node2D * _parent;
            PhysicData * _data;
            HorizontalSensorBox * _h_sensor;
            VerticalSensorBox * _v_sensor;
            uint8_t _control_lock_timer;

        protected:
            inline static const constexpr double AIR_ACCELERATION_SPEED = 0.09375f;
            inline static const constexpr double GRAVITY_FORCE = 0.21875f;
            inline static const constexpr double TOP_SPEED = 6.0f;

        public:
            AirPhysic() = delete;
            AirPhysic(Node2D *,PhysicData &,HorizontalSensorBox &,VerticalSensorBox &);
           ~AirPhysic();

            virtual void apply(const Input &);

            void manage_sensor();

            void update_position();
            
            void apply_air_drag();
            void apply_gravity();

            void check_jumping(const Input &);
            void check_inputs(const Input &);
            void check_wall_sensor();
            void check_ground_sensor();
            void check_top_sensor();

            void move_left();
            void move_right();

            void set_angle(float angle);
            void set_ground_angle(float rad);
            void set_wall_angle(float rad);
    };
}