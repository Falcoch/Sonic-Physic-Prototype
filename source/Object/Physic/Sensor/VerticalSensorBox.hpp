#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/ray_cast2d.hpp"

namespace godot {
    class VerticalSensorBox : public Node2D {
        GDCLASS(VerticalSensorBox,Node2D);
        private:
            RayCast2D _down_left_sensor;
            RayCast2D _down_right_sensor;

            RayCast2D _top_left_sensor;
            RayCast2D _top_right_sensor;

            float _down_height,_top_height;
            float _down_offset,_top_offset;
            float _x_offset;

            void _update_sensor();

        protected:
            static void _bind_methods();

        public:
            VerticalSensorBox();
            VerticalSensorBox(float down_height,float top_height,float x_offset=0.0f);
   virtual ~VerticalSensorBox();

            float get_down_height() const;
            float get_down_offset() const;
            float get_top_height() const;
            float get_top_offset() const;

            float get_x_offset() const;

            const RayCast2D & get_down_left() const;
            const RayCast2D & get_down_right() const;
            const RayCast2D & get_top_left() const;
            const RayCast2D & get_top_right() const;

            void set_down_height(float);
            void set_top_height(float);

            void set_down_offset(float);
            void set_top_offset(float);

            void set_x_offset(float);

            bool is_down_colliding() const;
            bool is_top_colliding() const;
            bool is_colliding() const;
            bool is_top_down_colliding() const;

            void enable_left(bool);
            void enable_right(bool); 

            void set_down_enabeled(bool);
            void set_top_enabeled(bool);

            void _draw();
    };
}