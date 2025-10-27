#pragma once

#include "SensorBox.hpp"
#include "PhysicData.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_map.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/tile_data.hpp"

namespace godot {
    class AirPhysic {
        private:
            SensorBox * _sensors;
            PhysicData * _data;
            Node2D * _parent;

        protected:
            inline static const constexpr double AIR_ACCELERATION_SPEED = 0.09375f;
            inline static const constexpr double GRAVITY_FORCE = 0.21875f;
            inline static const constexpr double TOP_SPEED = 6.0f;

        public:
            AirPhysic() = delete;
            AirPhysic(Node2D *,PhysicData *, SensorBox *);
   virtual ~AirPhysic();

            const SensorBox & get_sensors() const;
            const PhysicData & get_data() const;

            virtual void apply(const Input &);

            void manage_sensor();

            void update_position();
            
            void apply_air_drag();
            void apply_gravity();

            void check_jumping(const Input &);
            void check_inputs(const Input &);
            void check_wall_sensor();
            void check_ground_sensor();
            void check_top_sensor();

            static float get_tile_slope(const Vector2 &,TileMap *);
    };
}
