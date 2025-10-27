#pragma once

#include "Profile.hpp"


#include "../PlayerPhysic.hpp"
#include "../../Data/PhysicData.hpp"
#include "../../Sensor/HorizontalSensorBox.hpp"
#include "../../Sensor/VerticalSensorBox.hpp"

namespace godot {
    class AirPhysic : public PhysicProfile {
        private:
            PlayerPhysic * _parent;
            PlayerPhysicData * _data;

            const float _ACCELERATION_SPEED;
            const float _GRAVITY_FORCE;
            const float _TOP_SPEED;

        public:
            AirPhysic() = delete;
            AirPhysic(PlayerPhysic &,PlayerPhysicData &,float acceleration=0.09375f,float gravity_force=0.21875f,float top_speed=6.0f);

            virtual void apply(const Input &,double dt);
            virtual void set_data(PlayerPhysicData &);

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

            void set_ground_angle(float rad);
    };
}