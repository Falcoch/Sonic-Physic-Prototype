#include "SensorBox.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    SensorBox::SensorBox()
    : SensorBox(0.0f,0.0f) {
        
    }

    SensorBox::SensorBox(float width,float height) 
    : _width(width), _height(height), _down_offset(0.0f), _top_offset(0.0f), _mid_left_offset(0.0f), _mid_right_offset(0.0f) {
        this->_down_left_sensor.set_collide_with_areas(true);
        this->_down_left_sensor.set_collide_with_bodies(true);
        this->_down_left_sensor.set_hit_from_inside(true);
        this->add_child(&this->_down_left_sensor);
        
        this->_down_right_sensor.set_collide_with_areas(true);
        this->_down_right_sensor.set_collide_with_bodies(true);
        this->_down_right_sensor.set_hit_from_inside(true);
        this->add_child(&this->_down_right_sensor);
       
        this->_mid_left_sensor.set_collide_with_areas(true);
        this->_mid_left_sensor.set_collide_with_bodies(true);
        this->_mid_left_sensor.set_hit_from_inside(true);
        this->add_child(&this->_mid_left_sensor);

        this->_mid_right_sensor.set_collide_with_areas(true);
        this->_mid_right_sensor.set_collide_with_bodies(true);
        this->_mid_right_sensor.set_hit_from_inside(true);
        this->add_child(&this->_mid_right_sensor);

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

    SensorBox::~SensorBox() {
        this->remove_child(&this->_down_left_sensor);
        this->remove_child(&this->_down_right_sensor);
        this->remove_child(&this->_mid_left_sensor);
        this->remove_child(&this->_mid_right_sensor);
        this->remove_child(&this->_top_left_sensor);
        this->remove_child(&this->_top_right_sensor);
    }

    void SensorBox::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_height"),&SensorBox::get_height);
        ClassDB::bind_method(D_METHOD("set_height"),&SensorBox::set_height);
        ClassDB::bind_method(D_METHOD("get_width"),&SensorBox::get_width);
        ClassDB::bind_method(D_METHOD("set_width"),&SensorBox::set_width);

        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"Height"),"set_height","get_height");
        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"Width"),"set_width","get_width");

        ClassDB::bind_method(D_METHOD("get_down_offset"),&SensorBox::get_down_offset);
        ClassDB::bind_method(D_METHOD("set_down_offset"),&SensorBox::set_down_offset);
        ClassDB::bind_method(D_METHOD("get_top_offset"),&SensorBox::get_top_offset);
        ClassDB::bind_method(D_METHOD("set_top_offset"),&SensorBox::set_top_offset);

        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"down_offset"),"set_down_offset","get_down_offset");
        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"top_offset"),"set_top_offset","get_top_offset");

        ClassDB::bind_method(D_METHOD("get_mid_left_offset"),&SensorBox::get_mid_left_offset);
        ClassDB::bind_method(D_METHOD("set_mid_left_offset"),&SensorBox::set_mid_left_offset);
        ClassDB::bind_method(D_METHOD("get_mid_right_offset"),&SensorBox::get_mid_right_offset);
        ClassDB::bind_method(D_METHOD("set_mid_right_offset"),&SensorBox::set_mid_right_offset);

        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"mid_left_offset"),"set_mid_left_offset","get_mid_left_offset");
        ClassDB::add_property("SensorBox",PropertyInfo(Variant::FLOAT,"mid_right_offset"),"set_mid_right_offset","get_mid_right_offset");
    }

    void SensorBox::_update_sensor() {
        this->_down_left_sensor.set_position(Vector2(-this->_width,0.0f));
        this->_down_left_sensor.set_target_position(Vector2(0.0f,this->_height+this->_down_offset));

        this->_down_right_sensor.set_position(Vector2(this->_width,0.0f));
        this->_down_right_sensor.set_target_position(Vector2(0.0f,this->_height+this->_down_offset));

        this->_top_left_sensor.set_position(Vector2(-this->_width,0.0f));
        this->_top_left_sensor.set_target_position(Vector2(0.0f,-(this->_height+this->_top_offset)));

        this->_top_right_sensor.set_position(Vector2(this->_width,0.0f));
        this->_top_right_sensor.set_target_position(Vector2(0.0f,-(this->_height+this->_top_offset)));

        this->_mid_left_sensor.set_position(Vector2(0.0f,0.0f));
        this->_mid_left_sensor.set_target_position(Vector2(-(this->_width+this->_mid_left_offset),0.0f));

        this->_mid_right_sensor.set_position(Vector2(0.0f,0.0f));
        this->_mid_right_sensor.set_target_position(Vector2(this->_width+this->_mid_right_offset,0.0f));
        
    }

    float SensorBox::get_width() const {
        return this->_width;
    }

    float SensorBox::get_height() const {
        return this->_height;
    }

    float SensorBox::get_down_offset() const {
        return this->_down_offset;
    }

    float SensorBox::get_top_offset() const {
        return this->_top_offset;
    }

    float SensorBox::get_mid_left_offset() const {
        return this->_mid_left_offset;
    }

    float SensorBox::get_mid_right_offset() const {
        return this->_mid_right_offset;
    }

    const RayCast2D & SensorBox::get_down_left() const {
        return this->_down_left_sensor;
    }

    const RayCast2D & SensorBox::get_down_right() const {
        return this->_down_right_sensor;
    }

    const RayCast2D & SensorBox::get_top_left() const {
        return this->_top_left_sensor;
    }

    const RayCast2D & SensorBox::get_top_right() const {
        return this->_top_right_sensor;
    }

    const RayCast2D & SensorBox::get_mid_left() const {
        return this->_mid_left_sensor;
    }

    const RayCast2D & SensorBox::get_mid_right() const {
        return this->_mid_right_sensor;
    }

    Vector2 SensorBox::get_size() const {
        return Vector2(this->_width,this->_height);
    }

    void SensorBox::set_width(float w) {
        this->_width = w;
        this->_update_sensor();
    }

    void SensorBox::set_height(float h) {
        this->_height = h;
        this->_update_sensor();
    }

    void SensorBox::set_down_offset(float o) {
        this->_down_offset = o;
        this->_update_sensor();
    }

    void SensorBox::set_top_offset(float o) {
        this->_top_offset = o;
        this->_update_sensor();
    }

    void SensorBox::set_mid_left_offset(float o) {
        this->_mid_left_offset = o;
        this->_update_sensor();
    }

    void SensorBox::set_mid_right_offset(float o) {
        this->_mid_right_offset = o;
        this->_update_sensor();
    }

    bool SensorBox::is_down_colliding() const {
        return this->_down_left_sensor.is_colliding() || this->_down_right_sensor.is_colliding();
    }

    bool SensorBox::is_top_colliding() const {
        return this->_top_left_sensor.is_colliding() || this->_top_right_sensor.is_colliding();
    }

    bool SensorBox::is_mid_colliding() const {
        return this->_mid_left_sensor.is_colliding() || this->_mid_right_sensor.is_colliding();
    }

    bool SensorBox::is_vertical_colliding() const {
        return this->is_down_colliding() && this->is_top_colliding();
    }

    bool SensorBox::is_horizontal_colliding() const {
        return this->_mid_left_sensor.is_colliding() && this->_mid_right_sensor.is_colliding();
    }

    bool SensorBox::is_mid_left_colliding() const {
        return this->_mid_left_sensor.is_colliding();
    }

    bool SensorBox::is_mid_right_colliding() const {
        return this->_mid_right_sensor.is_colliding();
    }

    void SensorBox::set_down_enabled(bool s) {
        this->_down_left_sensor.set_enabled(s);
        this->_down_right_sensor.set_enabled(s);
    }

    void SensorBox::set_top_enabled(bool s) {
        this->_top_left_sensor.set_enabled(s);
        this->_top_right_sensor.set_enabled(s);
    }

    void SensorBox::set_mid_enabled(bool s) {
        this->_mid_left_sensor.set_enabled(s);
        this->_mid_right_sensor.set_enabled(s);
    }

    void SensorBox::set_mid_left_enabled(bool s) {
        this->_mid_left_sensor.set_enabled(s);
    }

    void SensorBox::set_mid_right_enabled(bool s) {
        this->_mid_right_sensor.set_enabled(s);
    }

    void SensorBox::set_size(const Vector2 & s) {
        this->_width = s.x;
        this->_height = s.y;
        this->_update_sensor();
    }

    void SensorBox::set_vertical_rotation(float rad) {
        this->_mid_left_sensor.set_rotation(rad);
        this->_mid_right_sensor.set_rotation(rad);
    }

    void SensorBox::set_horizontal_rotation(float rad) {
        this->_down_left_sensor.set_rotation(rad);
        this->_down_right_sensor.set_rotation(rad);
        this->_top_left_sensor.set_rotation(rad);
        this->_top_right_sensor.set_rotation(rad);
    }

    void SensorBox::set_horizontal_position(const Vector2 & v) {
        this->_mid_left_sensor.set_position(v);
        this->_mid_right_sensor.set_position(v);
    }

    void SensorBox::reset_offset() {
        this->_down_offset = 0.0f;
        this->_top_offset = 0.0f;
        this->_mid_left_offset = 0.0f;
        this->_mid_right_offset = 0.0f;
        this->_update_sensor();
    }

    void SensorBox::_draw() {
        CanvasItem::draw_line(this->_down_left_sensor.get_position(),this->_down_left_sensor.get_position()+this->_down_left_sensor.get_target_position(),Color(0.0f,1.0f,0.0f,1.0f),0.25f);
        CanvasItem::draw_line(this->_down_right_sensor.get_position(),this->_down_right_sensor.get_position()+this->_down_right_sensor.get_target_position(),Color(0.2f,1.0f,0.5f,1.0f),0.25f);

        CanvasItem::draw_line(this->_top_left_sensor.get_position(),this->_top_left_sensor.get_position()+this->_top_left_sensor.get_target_position(),Color(0.0f,0.70f,1.0f,1.0f),0.25f);
        CanvasItem::draw_line(this->_top_right_sensor.get_position(),this->_top_right_sensor.get_position()+this->_top_right_sensor.get_target_position(),Color(1.0f,1.0f,0.20f,1.0f),0.25f);

        CanvasItem::draw_line(this->_mid_left_sensor.get_position(),this->_mid_left_sensor.get_position()+this->_mid_left_sensor.get_target_position(),Color(1.0f,0.2f,1.0f,1.0f),0.25f);
        CanvasItem::draw_line(this->_mid_right_sensor.get_position(),this->_mid_right_sensor.get_position()+this->_mid_right_sensor.get_target_position(),Color(1.0f,0.30f,0.30f,1.0f),0.25f);
    }
}