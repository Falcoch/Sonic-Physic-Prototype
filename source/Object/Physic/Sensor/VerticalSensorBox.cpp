#include "VerticalSensorBox.hpp"

#include "../../../godot-cpp/include/godot_cpp/core/class_db.hpp" 
#include "../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    VerticalSensorBox::VerticalSensorBox()
    : VerticalSensorBox(19.0f,19.0f,10.0f) {

    }

    VerticalSensorBox::VerticalSensorBox(float down,float top,float x_offset) 
    : _down_height(down),_top_height(top),_down_offset(0.0f),_top_offset(0.0f),_x_offset(x_offset) {
        this->_down_left_sensor.set_collide_with_areas(true);
        this->_down_left_sensor.set_collide_with_bodies(true);
        this->_down_left_sensor.set_hit_from_inside(true);
        this->add_child(&this->_down_left_sensor);

        this->_down_right_sensor.set_collide_with_areas(true);
        this->_down_right_sensor.set_collide_with_bodies(true);
        this->_down_right_sensor.set_hit_from_inside(true);

        this->add_child(&this->_down_right_sensor);

        this->_top_left_sensor.set_collide_with_areas(true);
        this->_top_left_sensor.set_collide_with_bodies(true);
        this->_top_left_sensor.set_hit_from_inside(true);
        this->add_child(&this->_top_left_sensor);

        this->_top_right_sensor.set_collide_with_areas(true);
        this->_top_right_sensor.set_collide_with_bodies(true);
        this->_top_right_sensor.set_hit_from_inside(true);
        this->add_child(&this->_top_right_sensor);

        this->_update_sensor();
    }

    VerticalSensorBox::~VerticalSensorBox() {
        this->remove_child(&this->_down_left_sensor);
        this->remove_child(&this->_down_right_sensor);
        this->remove_child(&this->_top_left_sensor);
        this->remove_child(&this->_top_right_sensor);
    }

    void VerticalSensorBox::_update_sensor() {
        this->_down_left_sensor.set_position(Vector2(-this->_x_offset,0.0f));
        this->_down_left_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));

        this->_down_right_sensor.set_position(Vector2(this->_x_offset,0.0f));
        this->_down_right_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
    
        this->_top_left_sensor.set_position(Vector2(-this->_x_offset,0.0f));
        this->_top_left_sensor.set_target_position(Vector2(0,-(this->_top_height+this->_top_offset)));

        this->_top_right_sensor.set_position(Vector2(this->_x_offset,0.0f));
        this->_top_right_sensor.set_target_position(Vector2(0,-(this->_top_height+this->_top_offset)));
    }

    void VerticalSensorBox::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_down_height"),&VerticalSensorBox::get_down_height);
        ClassDB::bind_method(D_METHOD("set_down_height"),&VerticalSensorBox::set_down_height);
        ClassDB::bind_method(D_METHOD("get_top_height"),&VerticalSensorBox::get_top_height);
        ClassDB::bind_method(D_METHOD("set_top_height"),&VerticalSensorBox::set_top_height);

        ClassDB::add_property("VerticalSensorBox",PropertyInfo(Variant::FLOAT,"Down Height"),"set_down_height","get_down_height");
        ClassDB::add_property("VerticalSensorBox",PropertyInfo(Variant::FLOAT,"Top Height"),"set_top_height","get_top_height");

        ClassDB::bind_method(D_METHOD("get_down_offset"),&VerticalSensorBox::get_down_offset);
        ClassDB::bind_method(D_METHOD("set_down_offset"),&VerticalSensorBox::set_down_offset);
        ClassDB::bind_method(D_METHOD("get_top_offset"),&VerticalSensorBox::get_top_offset);
        ClassDB::bind_method(D_METHOD("set_top_offset"),&VerticalSensorBox::set_top_offset);

        ClassDB::add_property("VerticalSensorBox",PropertyInfo(Variant::FLOAT,"Down Offset"),"set_down_offset","get_down_offset");
        ClassDB::add_property("VerticalSensorBox",PropertyInfo(Variant::FLOAT,"Top Offset"),"set_top_offset","get_top_offset");

        ClassDB::bind_method(D_METHOD("get_x_offset"),&VerticalSensorBox::get_x_offset);
        ClassDB::bind_method(D_METHOD("set_x_offset"),&VerticalSensorBox::set_x_offset);

        ClassDB::add_property("VerticalSensorBox",PropertyInfo(Variant::FLOAT,"X Offset"),"set_x_offset","get_x_offset");
    }

    float VerticalSensorBox::get_down_height() const {
        return this->_down_height;
    }

    float VerticalSensorBox::get_top_height() const {
        return this->_top_height;
    }

    float VerticalSensorBox::get_down_offset() const {
        return this->_down_offset;
    }

    float VerticalSensorBox::get_top_offset() const {
        return this->_top_offset;
    }

    float VerticalSensorBox::get_x_offset() const {
        return this->_x_offset;
    }

    const RayCast2D & VerticalSensorBox::get_down_left() const {
        return this->_down_left_sensor;
    }

    const RayCast2D & VerticalSensorBox::get_down_right() const {
        return this->_down_right_sensor;
    }

    const RayCast2D & VerticalSensorBox::get_top_left() const {
        return this->_top_left_sensor;
    }

    const RayCast2D & VerticalSensorBox::get_top_right() const {
        return this->_top_right_sensor;
    }

    void VerticalSensorBox::set_down_height(float height) {
        this->_down_height = height;
        this->_down_right_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
        this->_down_left_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
    }

    void VerticalSensorBox::set_top_height(float height) {
        this->_top_height = height;
        this->_top_right_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
        this->_top_left_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
    }

    void VerticalSensorBox::set_down_offset(float offset) {
        this->_down_offset = offset;
        this->_down_right_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
        this->_down_left_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
    }

    void VerticalSensorBox::set_top_offset(float offset) {
        this->_top_offset = offset;
        this->_top_right_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
        this->_top_left_sensor.set_target_position(Vector2(0.0f,this->_down_height+this->_down_offset));
    } 

    void VerticalSensorBox::set_x_offset(float offset) {
        this->_x_offset = offset;

        this->_down_left_sensor.set_position(Vector2(-this->_x_offset,0.0f));
        this->_down_right_sensor.set_position(Vector2(this->_x_offset,0.0f));

        this->_top_left_sensor.set_position(Vector2(-this->_x_offset,0.0f));
        this->_top_right_sensor.set_position(Vector2(this->_x_offset,0.0f));
    }

    bool VerticalSensorBox::is_down_colliding() const {
        return this->_down_left_sensor.is_colliding() || this->_down_right_sensor.is_colliding();
    }

    bool VerticalSensorBox::is_top_colliding() const {
        return this->_top_left_sensor.is_colliding() || this->_top_right_sensor.is_colliding();
    }

    bool VerticalSensorBox::is_colliding() const {
        return this->is_down_colliding() || this->is_top_colliding();
    }

    bool VerticalSensorBox::is_top_down_colliding() const {
        return this->is_down_colliding() && this->is_top_colliding();
    }

    void VerticalSensorBox::enable_left(bool state) {
        this->_top_left_sensor.set_enabled(state);
        this->_down_left_sensor.set_enabled(state);
    }

    void VerticalSensorBox::enable_right(bool state) {
        this->_top_right_sensor.set_enabled(state);
        this->_down_right_sensor.set_enabled(state);
    }

    void VerticalSensorBox::set_down_enabeled(bool state) {
        this->_down_left_sensor.set_enabled(state);
        this->_down_right_sensor.set_enabled(state);
    }

    void VerticalSensorBox::set_top_enabeled(bool state) {
        this->_top_left_sensor.set_enabled(state);
        this->_top_right_sensor.set_enabled(state);
    }

    void VerticalSensorBox::_draw() {
        CanvasItem::draw_line(this->_down_left_sensor.get_position(),this->_down_left_sensor.get_position()+this->_down_left_sensor.get_target_position(),Color(0.0f,0.5f,0.0f,1.0f),1.0f);
        CanvasItem::draw_line(this->_down_right_sensor.get_position(),this->_down_right_sensor.get_position()+this->_down_right_sensor.get_target_position(),Color(0.25f,0.5f,0.25f,1.0f),1.0f);

        CanvasItem::draw_line(this->_top_left_sensor.get_position(),this->_top_left_sensor.get_position()+this->_top_left_sensor.get_target_position(),Color(0.0f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->_top_right_sensor.get_position(),this->_top_right_sensor.get_position()+this->_top_right_sensor.get_target_position(),Color(0.5f,0.5f,0.25f,1.0f),1.0f);
    }
}