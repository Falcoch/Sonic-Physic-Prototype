#include "PlayerPhysic.hpp"

#include "../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    PlayerPhysic::PlayerPhysic() 
    : _data(),_h_sensor(),_v_sensor(),_ground_physic(this,this->_data,this->_h_sensor,this->_v_sensor),_active(false),_air_physic(this,this->_data,this->_h_sensor,this->_v_sensor) {
        this->_data.ground_angle = 0.0f;
        this->_data.ground_speed = 0.0f;

        this->_data.grounded = true;
        this->_data.jumping = false;
        this->_data.can_jump = false;

        this->_data.mode = FLOOR;
        this->_data.speed = Vector2(0.0f,0.0f);
        this->_data.tileset = NodePath();

        this->add_child(&this->_h_sensor);
        this->add_child(&this->_v_sensor);
    }

    PlayerPhysic::~PlayerPhysic() {
        this->remove_child(&this->_h_sensor);
        this->remove_child(&this->_v_sensor);
    }

    void PlayerPhysic::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_tileset"),&PlayerPhysic::get_tileset);
        ClassDB::bind_method(D_METHOD("set_tileset"),&PlayerPhysic::set_tileset);

        ClassDB::add_property("PlayerPhysic",PropertyInfo(Variant::NODE_PATH,"Tile Map"),"set_tileset","get_tileset");
    }

    const PhysicData & PlayerPhysic::get_data() const {
        return this->_data;
    }

    const HorizontalSensorBox & PlayerPhysic::get_h_sensor_box() const {
        return this->_h_sensor;
    }

    const VerticalSensorBox & PlayerPhysic::get_v_sensor_box() const {
        return this->_v_sensor;
    }

    const NodePath & PlayerPhysic::get_tileset() const {
        return this->_data.tileset;
    }

    void PlayerPhysic::set_tileset(const NodePath & tileset) {
        this->_data.tileset = tileset;
    }

    void PlayerPhysic::_physics_process(double delta) {
        if(this->_active) {
            this->_v_sensor.set_down_offset(this->_data.ground_speed != 0.0f && this->_data.grounded && !this->_data.jumping ? this->_v_sensor.get_down_height() : 0.0f);
            if(this->_data.grounded) {
                this->_ground_physic.apply(*Input::get_singleton());
            }
            else {
                this->_air_physic.apply(*Input::get_singleton());
            }
        }
        else {
            if(Input::get_singleton()->is_action_pressed("ui_select")) {
                this->_active = true;
            }
        }
    }

    void PlayerPhysic::_draw() {

        // H
        CanvasItem::draw_line(this->get_h_sensor_box().get_mid_left().get_position(),this->get_h_sensor_box().get_mid_left().get_position()+this->get_h_sensor_box().get_mid_left().get_target_position(),Color(0.5f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->get_h_sensor_box().get_mid_right().get_position(),this->get_h_sensor_box().get_mid_right().get_position()+this->get_h_sensor_box().get_mid_right().get_target_position(),Color(0.75f,0.25f,0.25f,1.0f),1.0f);

        // V
        CanvasItem::draw_line(this->get_v_sensor_box().get_down_left().get_position(),this->get_v_sensor_box().get_down_left().get_position()+this->get_v_sensor_box().get_down_left().get_target_position(),Color(0.0f,0.5f,0.0f,1.0f),1.0f);
        CanvasItem::draw_line(this->get_v_sensor_box().get_down_right().get_position(),this->get_v_sensor_box().get_down_right().get_position()+this->get_v_sensor_box().get_down_right().get_target_position(),Color(0.25f,0.5f,0.25f,1.0f),1.0f);

        CanvasItem::draw_line(this->get_v_sensor_box().get_top_left().get_position(),this->get_v_sensor_box().get_top_left().get_position()+this->get_v_sensor_box().get_top_left().get_target_position(),Color(0.0f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->get_v_sensor_box().get_top_right().get_position(),this->get_v_sensor_box().get_top_right().get_position()+this->get_v_sensor_box().get_top_right().get_target_position(),Color(0.5f,0.5f,0.25f,1.0f),1.0f);
    }
}