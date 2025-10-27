#pragma once

#include <memory>

#include "AirPhysic.hpp"
#include "GroundPhysic.hpp"
#include "SensorBox.hpp"
#include "PhysicData.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/classes/node2d.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/theme_db.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/font.hpp"

namespace godot {
    class PlayerPhysic : public Node2D{
        GDCLASS(PlayerPhysic,Node2D)
        private:
            PhysicData _data;
            SensorBox _sensors;

            std::unique_ptr<AirPhysic> _air_physic;
            std::unique_ptr<GroundPhysic> _ground_physic;
            
            bool _active;

        protected:
            static void _bind_methods();

        public:
            PlayerPhysic();
           ~PlayerPhysic();

            const SensorBox & get_sensors() const;
            const PhysicData & get_data() const;

            Vector2 get_sensors_size() const;
            Vector2 get_sensors_vertical_offset() const;
            Vector2 get_sensors_horizontal_offset() const;
            const NodePath & get_tileset() const;

            void set_data(const PhysicData &);

            void set_sensors_size(const Vector2 &);
            void set_sensors_vertical_offset(const Vector2 &);
            void set_sensors_horizontal_offset(const Vector2 &);
            void set_tileset(const NodePath &);

            void _physics_process(double);
    };
}