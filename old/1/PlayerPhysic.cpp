#include "PlayerPhysic.hpp"

namespace godot {
    PlayerPhysic::PlayerPhysic() 
    : _data(),_sensors(),_air_physic(nullptr),_ground_physic(nullptr),_active(false) {
        this->_data.ground_angle = 0.0f;
        this->_data.ground_speed = 0.0f;
        this->_data.grounded = false;
        this->_data.jumping = false;
        this->_data.can_jump = false;
        this->_data.mode = PhysicMode::FLOOR;
        this->_data.speed = Vector2(0.0f,0.0f);

        this->_air_physic = std::make_unique<AirPhysic>(this,&this->_data,&this->_sensors);
        this->_ground_physic = std::make_unique<GroundPhysic>(this,&this->_data,&this->_sensors);

        this->add_child(&this->_sensors);
    }

    PlayerPhysic::~PlayerPhysic() {
        this->remove_child(&this->_sensors);
    }

    const SensorBox & PlayerPhysic::get_sensors() const {
        return this->_sensors;
    }

    const PhysicData & PlayerPhysic::get_data() const {
        return this->_data;
    }

    Vector2 PlayerPhysic::get_sensors_size() const {
        return this->_sensors.get_size();
    }

    Vector2 PlayerPhysic::get_sensors_vertical_offset() const {
        return Vector2(this->_sensors.get_top_offset(),this->_sensors.get_down_offset());
    }

    Vector2 PlayerPhysic::get_sensors_horizontal_offset() const {
        return Vector2(this->_sensors.get_mid_left_offset(),this->_sensors.get_mid_right_offset());
    }

    const NodePath & PlayerPhysic::get_tileset() const {
        return this->_data.tileset;
    }

    void PlayerPhysic::set_data(const PhysicData & d) {
        this->_data = d;
    }

    void PlayerPhysic::set_sensors_size(const Vector2 & s) {
        this->_sensors.set_width(s.x);
        this->_sensors.set_height(s.y);
    }

    void PlayerPhysic::set_sensors_vertical_offset(const Vector2 & s) {
        this->_sensors.set_top_offset(s.x);
        this->_sensors.set_down_offset(s.y);
    }

    void PlayerPhysic::set_sensors_horizontal_offset(const Vector2 & s) {
        this->_sensors.set_mid_left_offset(s.x);
        this->_sensors.set_mid_right_offset(s.y);
    }

    void PlayerPhysic::set_tileset(const NodePath & node_path) {
        this->_data.tileset = node_path;
    }

    void PlayerPhysic::_bind_methods() {
        ClassDB::bind_method(D_METHOD("set_sensors_size"),&PlayerPhysic::set_sensors_size);
        ClassDB::bind_method(D_METHOD("get_sensors_size"),&PlayerPhysic::get_sensors_size);

        ClassDB::bind_method(D_METHOD("set_sensors_vertical_offset"),&PlayerPhysic::set_sensors_vertical_offset);
        ClassDB::bind_method(D_METHOD("get_sensors_vertical_offset"),&PlayerPhysic::get_sensors_vertical_offset);

        ClassDB::bind_method(D_METHOD("set_sensors_horizontal_offset"),&PlayerPhysic::set_sensors_horizontal_offset);
        ClassDB::bind_method(D_METHOD("get_sensors_horizontal_offset"),&PlayerPhysic::get_sensors_horizontal_offset);

        ClassDB::bind_method(D_METHOD("get_tileset"),&PlayerPhysic::get_tileset);
        ClassDB::bind_method(D_METHOD("set_tileset"),&PlayerPhysic::set_tileset);

        ClassDB::add_property("PlayerPhysic",PropertyInfo(Variant::VECTOR2,"Size"),"set_sensors_size","get_sensors_size");
        ClassDB::add_property("PlayerPhysic",PropertyInfo(Variant::VECTOR2,"Vertical Offset"),"set_sensors_vertical_offset","get_sensors_vertical_offset");
        ClassDB::add_property("PlayerPhysic",PropertyInfo(Variant::VECTOR2,"Horizontal Offset"),"set_sensors_horizontal_offset","get_sensors_horizontal_offset");
        ClassDB::add_property("PlayerPhysic",PropertyInfo(Variant::NODE_PATH,"Tilemap"),"set_tileset","get_tileset");
    }

    void PlayerPhysic::_physics_process(double delta) {
        if(this->_active) {
            /*if(this->_data.ground_speed != 0.0f) {
                this->_sensors.set_down_offset(this->_sensors.get_height());
            }
            else {
                this->_sensors.set_down_offset(0.0f);  
            }*/

            if(this->_data.grounded) {
                this->_ground_physic->apply(*Input::get_singleton());
            }
            else {
                this->_air_physic->apply(*Input::get_singleton());
            }
        }
        else {
            if(Input::get_singleton()->is_action_pressed("ui_select")) {
                this->_active = true;
            }
        }
    }
}