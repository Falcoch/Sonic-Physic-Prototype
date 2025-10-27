#pragma once

#include "../../../../godot-cpp/include/godot_cpp/variant/vector2.hpp"
#include "../../../../godot-cpp/gen/include/godot_cpp/variant/node_path.hpp"
#include "../../../../godot-cpp/gen/include/godot_cpp/classes/tile_map.hpp"
#include "../../../../godot-cpp/gen/include/godot_cpp/classes/tile_data.hpp"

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

    class PlayerPhysicData : public Node2D {
        GDCLASS(PlayerPhysicData,Node2D);
        private:
            float _ground_angle;
            float _ground_speed;
            PhysicMode _mode;
            bool _grounded; 
            bool _can_jump;
            bool _jumping; 
            
            Vector2 _speed;
            NodePath _tileset;

        protected:
            static void _bind_methods();

        public:
            PlayerPhysicData();

            float get_ground_angle() const;
            float get_ground_angle_rad() const;
            float get_ground_speed() const;
            bool is_grounded() const;
            bool is_jumping() const;   
            bool can_jump() const;         

            const Vector2 & get_speed() const;
            const NodePath & get_tileset() const;
            PhysicMode get_mode() const;

            void set_ground_angle(float);

            void set_ground_speed(float);
            void add_ground_speed(float);

            void set_grounded(bool);
            void set_can_jump(bool); 
            void set_jumping(bool);

            void set_speed(const Vector2 &);
            void set_speed(float,float);
            void set_speed_x(float);
            void set_speed_y(float);

            void add_speed(const Vector2 &);
            void add_speed(float,float);
            void add_speed_x(float);
            void add_speed_y(float);

            void set_mode(PhysicMode);

            void set_tileset(const NodePath &);
            
    };

    PhysicMode Angle_To_Mode_Ground(float rad);
    PhysicMode Angle_To_Mode_Wall(float rad);

    float Mode_To_Angle(PhysicMode mode);
    float get_tilemap_slope(const TileMap * tilemap,const Vector2 & position);
}