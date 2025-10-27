#pragma once

#include "../../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"

#include <memory>

#include "../Data/PhysicData.hpp"
#include "./PhysicProfile/Profile.hpp"

#include "../Sensor/HorizontalSensorBox.hpp"
#include "../Sensor/VerticalSensorBox.hpp"

namespace godot {
    class PlayerPhysic : public Node2D {
        GDCLASS(PlayerPhysic,Node2D);
        private:
            PlayerPhysicData _data;

            HorizontalSensorBox _h_sensor;
            VerticalSensorBox _v_sensor;

            std::shared_ptr<PhysicProfile> _ground;
            std::shared_ptr<PhysicProfile> _air;

            bool _active;

        protected:
            static void _bind_methods();

        public:
            PlayerPhysic();
           ~PlayerPhysic();

            HorizontalSensorBox & get_h_sensor();
            VerticalSensorBox & get_v_sensor();

            void set_tileset(const NodePath &);
            const NodePath & get_tileset() const;
           
            void _physics_process(double);
            void _draw();
    };
}