#include "PlayerPhysic.hpp"

#include "../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

#include "PhysicProfile/Ground.hpp"
#include "PhysicProfile/Air.hpp"

namespace godot {

    class GroundPhysic;
    class AirPhysic;

    PlayerPhysic::PlayerPhysic() 
    : _data(),
     _h_sensor(),
     _v_sensor(),
     _ground(new GroundPhysic(*this,this->_data)),
     _air(new AirPhysic(*this,this->_data)),
     _active(false) {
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

    HorizontalSensorBox & PlayerPhysic::get_h_sensor() {
        return this->_h_sensor;
    }

    VerticalSensorBox & PlayerPhysic::get_v_sensor() {
        return this->_v_sensor;
    }

    void PlayerPhysic::set_tileset(const NodePath & path) {
        if(!path.is_empty()) {
            this->_data.set_tileset(path);
        }
    }

    const NodePath & PlayerPhysic::get_tileset() const {
        return this->_data.get_tileset();
    }

    void PlayerPhysic::_physics_process(double delta) {
        if(this->_active) {
            this->_v_sensor.set_down_offset(this->_data.get_ground_speed() != 0.0f && this->_data.is_grounded() && !this->_data.is_jumping() ? this->_v_sensor.get_down_height() : 0.0f);
            if(this->_data.is_grounded()) {
                this->_ground->apply(*Input::get_singleton(),delta);
            }
            else {
                this->_air->apply(*Input::get_singleton(),delta);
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
        CanvasItem::draw_line(this->_h_sensor.get_mid_left().get_position(),this->_h_sensor.get_mid_left().get_position()+this->_h_sensor.get_mid_left().get_target_position(),Color(0.5f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->_h_sensor.get_mid_right().get_position(),this->_h_sensor.get_mid_right().get_position()+this->_h_sensor.get_mid_right().get_target_position(),Color(0.75f,0.25f,0.25f,1.0f),1.0f);

        // V
        CanvasItem::draw_line(this->_v_sensor.get_down_left().get_position(),this->_v_sensor.get_down_left().get_position()+this->_v_sensor.get_down_left().get_target_position(),Color(0.0f,0.5f,0.0f,1.0f),1.0f);
        CanvasItem::draw_line(this->_v_sensor.get_down_right().get_position(),this->_v_sensor.get_down_right().get_position()+this->_v_sensor.get_down_right().get_target_position(),Color(0.25f,0.5f,0.25f,1.0f),1.0f);

        CanvasItem::draw_line(this->_v_sensor.get_top_left().get_position(),this->_v_sensor.get_top_left().get_position()+this->_v_sensor.get_top_left().get_target_position(),Color(0.0f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->_v_sensor.get_top_right().get_position(),this->_v_sensor.get_top_right().get_position()+this->_v_sensor.get_top_right().get_target_position(),Color(0.5f,0.5f,0.25f,1.0f),1.0f);
    }
}