#pragma once

#include <optional>
#include <memory>

#include "Profile.hpp"

#include "../PlayerPhysic.hpp"
#include "../../Data/PhysicData.hpp"
#include "../../Sensor/HorizontalSensorBox.hpp"
#include "../../Sensor/VerticalSensorBox.hpp"

namespace godot {
    class GroundPhysic : public PhysicProfile {
        private:
            PlayerPhysic * _parent;
            PlayerPhysicData * _data;

            const float _ACCELERATION_SPEED;
            const float _DECELERATION_SPEED;
            const float _FRICTION_SPEED;
            const float _TOP_SPEED;
            const float _JUMP_FORCE;
            
            uint8_t _control_lock_timer;
            uint8_t _control_slop_timer;

        protected:
            inline static const constexpr double SLOPE_FACTOR_NORMAL = 0.125f;
            inline static const constexpr double SLIPPING_FALLING = 46.0f;

            inline static const constexpr uint8_t CONTROL_LOCK_TIME_FULL = 30;
            inline static const constexpr uint8_t CONTROL_SLOP_TIME_FULL = 3;

        public:
            GroundPhysic() = delete;
            GroundPhysic(PlayerPhysic &,PlayerPhysicData &,float acceleration=0.046875f,float deceleration=0.5f,float friction=0.046875f,float top_speed=6.0f,float jump_force=6.5f);

            virtual void apply(const Input &,double dt);

            void manage_sensor();

            void update_position(double);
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