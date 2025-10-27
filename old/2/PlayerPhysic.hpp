#pragma once

#include "../../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"

#include "../Data/PhysicData.hpp"

#include "../Sensor/HorizontalSensorBox.hpp"
#include "../Sensor/VerticalSensorBox.hpp"

#include "GroundPhysic.hpp"
#include "AirPhysic.hpp"

namespace godot {
    class PlayerPhysic : public Node2D {
        GDCLASS(PlayerPhysic,Node2D);
        private:
            PhysicData _data;

            HorizontalSensorBox _h_sensor;
            VerticalSensorBox _v_sensor;

            GroundPhysic _ground_physic;
            AirPhysic _air_physic;

            bool _active;

        protected:
            static void _bind_methods();

        public:
            PlayerPhysic();
           ~PlayerPhysic();

            const PhysicData & get_data() const;

            const HorizontalSensorBox & get_h_sensor_box() const;
            const VerticalSensorBox & get_v_sensor_box() const;

            const NodePath & get_tileset() const;
            void set_tileset(const NodePath &);

            void _physics_process(double);
            void _draw();
    };
}