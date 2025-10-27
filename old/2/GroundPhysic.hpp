#pragma once

#include "../../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"
#include "../../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"

#include "../Data/PhysicData.hpp"
#include "../Sensor/HorizontalSensorBox.hpp"
#include "../Sensor/VerticalSensorBox.hpp"

namespace godot {
    class GroundPhysic {
        private:
            Node2D * _parent;
            PhysicData * _data;
            HorizontalSensorBox * _h_sensor;
            VerticalSensorBox * _v_sensor;
            uint8_t _control_lock_timer,_slope_lock_timer;

        protected:
            inline static const constexpr double SLOPE_FACTOR_NORMAL = 0.125f;

            inline static const constexpr double ACCELERATION_SPEED = 0.046875f;
            inline static const constexpr double DECELERATION_SPEED = 0.5f;
            inline static const constexpr double FRICTION_SPEED = 0.046875f;
            inline static const constexpr double TOP_SPEED = 6.0f;

            inline static const constexpr double JUMP_FORCE = 6.5f;

            inline static const constexpr double SLIPPING_FALLING = 46.0f;

            inline static const constexpr uint8_t CONTROL_LOCK_TIME_FULL = 30;
            inline static const constexpr uint8_t CONTROL_SLOP_TIME_FULL = 3;

        public:
            GroundPhysic() = delete;
            GroundPhysic(Node2D * parent,PhysicData &,HorizontalSensorBox &,VerticalSensorBox &);
           ~GroundPhysic();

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

            void jump();  

            void set_ground_angle(float);

            void move_left();
            void move_right();
    };
}