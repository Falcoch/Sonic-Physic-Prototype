#include "HorizontalSensorBox.hpp"

namespace godot {
    HorizontalSensorBox::HorizontalSensorBox() 
    : HorizontalSensorBox(11.0f,11.0f,0.0f) {

    }

    HorizontalSensorBox::HorizontalSensorBox(float left_width,float right_width,float y_offset) 
    : _left_width(left_width),_right_width(right_width),_y_offset(y_offset) {
        this->_mid_left_sensor.set_collide_with_areas(true);
        this->_mid_left_sensor.set_collide_with_bodies(true);
        this->_mid_left_sensor.set_hit_from_inside(true);
        this->add_child(&this->_mid_left_sensor);

        this->_mid_right_sensor.set_collide_with_areas(true);
        this->_mid_right_sensor.set_collide_with_bodies(true);
        this->_mid_right_sensor.set_hit_from_inside(true);
        this->add_child(&this->_mid_right_sensor);

        this->_update_sensor();
    }

    HorizontalSensorBox::~HorizontalSensorBox() {
        this->remove_child(&this->_mid_left_sensor);
        this->remove_child(&this->_mid_right_sensor);
    }

    void HorizontalSensorBox::_update_sensor() {
        this->_mid_left_sensor.set_position(Vector2(0.0f,this->_y_offset));
        this->_mid_left_sensor.set_target_position(Vector2((-this->_left_width),0.0f));

        this->_mid_right_sensor.set_position(Vector2(0.0f,this->_y_offset));
        this->_mid_right_sensor.set_target_position(Vector2((this->_right_width),0.0f));
    }

    void HorizontalSensorBox::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_left_width"),&HorizontalSensorBox::get_left_width);
        ClassDB::bind_method(D_METHOD("set_left_width"),&HorizontalSensorBox::set_left_width);
        ClassDB::bind_method(D_METHOD("get_right_width"),&HorizontalSensorBox::get_right_width);
        ClassDB::bind_method(D_METHOD("set_right_width"),&HorizontalSensorBox::set_right_width);

        ClassDB::add_property("HorizontalSensorBox",PropertyInfo(Variant::FLOAT,"Left Width"),"set_left_width","get_left_width");
        ClassDB::add_property("HorizontalSensorBox",PropertyInfo(Variant::FLOAT,"Right Width"),"set_right_width","get_right_width");

        ClassDB::bind_method(D_METHOD("get_y_offset"),&HorizontalSensorBox::get_y_offset);
        ClassDB::bind_method(D_METHOD("set_y_offset"),&HorizontalSensorBox::set_y_offset);

        ClassDB::add_property("HorizontalSensorBox",PropertyInfo(Variant::FLOAT,"Y Offset"),"set_y_offset","get_y_offset");
    }

    float HorizontalSensorBox::get_left_width() const {
        return this->_left_width;
    }

    float HorizontalSensorBox::get_right_width() const {
        return this->_right_width;
    }

    float HorizontalSensorBox::get_y_offset() const {
        return this->_y_offset;
    }

    const RayCast2D & HorizontalSensorBox::get_mid_left() const {
        return this->_mid_left_sensor;
    }

    const RayCast2D & HorizontalSensorBox::get_mid_right() const {
        return this->_mid_right_sensor;
    }

    void HorizontalSensorBox::set_left_width(float width) {
        this->_left_width = width;
    }

    void HorizontalSensorBox::set_right_width(float width) {
        this->_right_width = width;
    }

    void HorizontalSensorBox::set_y_offset(float offset) {
        this->_y_offset = offset;
    }

    bool HorizontalSensorBox::is_mid_colliding() const {
        return this->_mid_left_sensor.is_colliding() || this->_mid_right_sensor.is_colliding();
    }

    bool HorizontalSensorBox::is_left_colliding() const {
        return this->_mid_left_sensor.is_colliding();
    }

    bool HorizontalSensorBox::is_right_colliding() const {
        return this->_mid_right_sensor.is_colliding();
    }

    void HorizontalSensorBox::_draw() {
        CanvasItem::draw_line(this->_mid_left_sensor.get_position(),this->_mid_left_sensor.get_position()+this->_mid_left_sensor.get_target_position(),Color(0.5f,0.25f,0.5f,1.0f),1.0f);
        CanvasItem::draw_line(this->_mid_right_sensor.get_position(),this->_mid_right_sensor.get_position()+this->_mid_right_sensor.get_target_position(),Color(0.75f,0.25f,0.25f,1.0f),1.0f);
    }
}