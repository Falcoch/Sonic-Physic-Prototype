#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_map.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_data.hpp"
#include "Sensor_Box.hpp"

namespace godot {


    enum Mode : unsigned int {
        FLOOR = 0,
        RIGHT = 90,
        CEILLING = 180,
        LEFT = 270,
        
    };
    
    class Player_Physic : public Node2D {
        GDCLASS(Player_Physic,Node2D);
        private:
            Vector2 _speed;
            float _ground_speed,_ground_angle;
            bool _grounded;
            bool _active;
            bool _jumping;
            Mode _mode;
            NodePath _tileset;
            Sensor_Box _sensors;

            inline static const constexpr double SLOPE_FACTOR_NORMAL = 0.125f;
            inline static const constexpr double SLOPE_FACTOR_ROLLUP = 0.078125f;
            inline static const constexpr double SLOPE_FACTOR_ROLLDOWN = 0.3125f;

            inline static const constexpr double ACCELERATION_SPEED = 0.046875f;
            inline static const constexpr double DECELERATION_SPEED = 0.5f;
            inline static const constexpr double FRICTION_SPEED = 0.046875f;
            inline static const constexpr double TOP_SPEED = 6.0f;

            inline static const constexpr double AIR_ACCELERATION_SPEED = 0.09375f;
            inline static const constexpr double GRAVITY_FORCE = 0.21875f;
            inline static const constexpr double JUMP_FORCE = 6.5f;
            
        protected:
            static void _bind_methods();

        public:
            Player_Physic();
           ~Player_Physic();

            Vector2 get_size() const;
            Vector2 get_speed() const;
            float get_ground_speed() const;
            float get_ground_angle() const;
            unsigned int get_mode() const;
            NodePath get_tileset() const;

            void set_size(const Vector2 &);
            void set_speed(const Vector2 &);
            void set_ground_speed(float);
            void set_mode(const Mode &);
            void set_tileset(const NodePath &);

            void update_position();
            void check_wall_sensor();
            void check_ground_sensor();
            void manage_sensors();

            void grounded_update_ground_speed();
            void grounded_check_jumping();
            void grounded_check_inputs();

            void air_check_jumping();
            void air_check_inputs();
            void air_apply_air_drag();
            void air_apply_gravity();

            float get_tile_slope(const Vector2 &);
            void set_ground_angle(float);
            

            void _physics_process(double);  

            static float Mode_To_Angle(Mode mode);          
    };
}