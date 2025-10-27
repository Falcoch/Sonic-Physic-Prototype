#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/ray_cast2d.hpp"

namespace godot {
    class Sensor_Box : public Node2D {
        GDCLASS(Sensor_Box,Node2D);
        private:
            RayCast2D _down_left_sensor;
            RayCast2D _down_right_sensor;

            RayCast2D _mid_left_sensor;
            RayCast2D _mid_right_sensor;

            RayCast2D _up_left_sensor;
            RayCast2D _up_right_sensor;

            float _width,_height;
            float _mid_x_offset,_down_y_offset;

            void _update_sensor();

        protected:
            static void _bind_methods();

        public:
            Sensor_Box();
            Sensor_Box(float width,float height);
           ~Sensor_Box();
            
            void set_width(float);
            void set_height(float);

            void set_mid_x_offset(float);
            void set_down_y_offset(float);

            void set_up_enabled(bool);
            void set_down_enabled(bool);
           
            float get_width() const;
            float get_height() const;

            float get_mid_x_offset() const;
            float get_down_y_offset() const;

            RayCast2D & get_down_left();
            RayCast2D & get_down_right(); 
            RayCast2D & get_mid_left();
            RayCast2D & get_mid_right();
            RayCast2D & get_up_left();
            RayCast2D & get_up_right();
            
            bool is_down_colliding() const;
            bool is_left_colliding() const;
            bool is_right_colliding() const;
            bool is_up_colliding() const;
            bool is_mid_colliding() const;

            void _process(double);
    };
}