#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/ray_cast2d.hpp"

namespace godot {
    class SensorBox : public Node2D {
        GDCLASS(SensorBox,Node2D);
        private:
            RayCast2D _down_left_sensor;
            RayCast2D _down_right_sensor;

            RayCast2D _mid_left_sensor;
            RayCast2D _mid_right_sensor;

            RayCast2D _top_left_sensor;
            RayCast2D _top_right_sensor;

            float _width,_height;
            float _down_offset,_top_offset;
            float _mid_left_offset,_mid_right_offset;

            void _update_sensor();

        protected:
            static void _bind_methods();

        public:
            SensorBox();
            SensorBox(float,float);
   virtual ~SensorBox();

            float get_width() const;
            float get_height() const;
            float get_down_offset() const;
            float get_top_offset() const;
            float get_mid_left_offset() const;
            float get_mid_right_offset() const;
            
            Vector2 get_size() const;

            const RayCast2D & get_down_left() const;
            const RayCast2D & get_down_right() const;
            const RayCast2D & get_top_left() const;
            const RayCast2D & get_top_right() const;
            const RayCast2D & get_mid_left() const;
            const RayCast2D & get_mid_right() const;

            void set_width(float);
            void set_height(float);
            void set_down_offset(float);
            void set_top_offset(float);
            void set_mid_left_offset(float);
            void set_mid_right_offset(float);

            bool is_down_colliding() const;
            bool is_top_colliding() const;
            bool is_mid_colliding() const;

            bool is_vertical_colliding() const;
            bool is_horizontal_colliding() const;
            
            bool is_mid_left_colliding() const;
            bool is_mid_right_colliding() const;

            void set_down_enabled(bool);
            void set_top_enabled(bool);
            void set_mid_enabled(bool);

            void set_mid_left_enabled(bool);
            void set_mid_right_enabled(bool);

            void set_size(const Vector2 &);

            void set_vertical_rotation(float);
            void set_horizontal_rotation(float);

            void set_horizontal_position(const Vector2 &);

            void reset_offset();

            void _draw();
    };
}