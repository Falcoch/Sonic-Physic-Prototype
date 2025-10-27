#pragma once

#include "../../../godot-cpp/gen/include/godot_cpp/classes/ray_cast2d.hpp"

namespace godot {
    class HorizontalSensorBox : public Node2D {
        GDCLASS(HorizontalSensorBox,Node2D);
        private:
            RayCast2D _mid_left_sensor;
            RayCast2D _mid_right_sensor;

            float _left_width,_right_width;
            float _y_offset;

            void _update_sensor();
        
        protected:
            static void _bind_methods();

        public:
            HorizontalSensorBox();
            HorizontalSensorBox(float left_width,float right_width,float y_offset=0.0f);
   virtual ~HorizontalSensorBox();

            float get_left_width() const;
            float get_right_width() const;

            float get_y_offset() const;

            const RayCast2D & get_mid_left() const;
            const RayCast2D & get_mid_right() const;

            void set_left_width(float);
            void set_right_width(float);

            void set_y_offset(float);

            bool is_mid_colliding() const;
            bool is_left_colliding() const;
            bool is_right_colliding() const;

            void copy(const HorizontalSensorBox &);

            void _draw();

    };
}