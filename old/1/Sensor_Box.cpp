#include "Sensor_Box.hpp"

#include "../../godot-cpp/include/godot_cpp/core/class_db.hpp" 

namespace godot {
    Sensor_Box::Sensor_Box()
    : Sensor_Box(16.0f,32.0f) {
        //! Godot Need Default Construtor
    }

    Sensor_Box::Sensor_Box(float width,float height) 
    : _width(width),_height(height),_mid_x_offset(0.0f),_down_y_offset(0.0f) {
        this->_down_left_sensor.set_collide_with_areas(true);
        this->_down_left_sensor.set_collide_with_bodies(true);
        this->_down_left_sensor.set_hit_from_inside(false);
        this->add_child(&this->_down_left_sensor);
        
        this->_down_right_sensor.set_collide_with_areas(true);
        this->_down_right_sensor.set_collide_with_bodies(true);
        this->_down_right_sensor.set_hit_from_inside(false);
        this->add_child(&this->_down_right_sensor);
       
        this->_mid_left_sensor.set_collide_with_areas(true);
        this->_mid_left_sensor.set_collide_with_bodies(true);
        this->_mid_left_sensor.set_hit_from_inside(false);
        this->add_child(&this->_mid_left_sensor);

        this->_mid_right_sensor.set_collide_with_areas(true);
        this->_mid_right_sensor.set_collide_with_bodies(true);
        this->_mid_right_sensor.set_hit_from_inside(false);
        this->add_child(&this->_mid_right_sensor);

        this->_up_left_sensor.set_collide_with_areas(true);
        this->_up_left_sensor.set_collide_with_bodies(true);
        this->_up_left_sensor.set_hit_from_inside(false);
        this->add_child(&this->_up_left_sensor);

        this->_up_right_sensor.set_collide_with_areas(true);
        this->_up_right_sensor.set_collide_with_bodies(true);
        this->_up_right_sensor.set_hit_from_inside(false);
        this->add_child(&this->_up_right_sensor);

        this->_update_sensor();
    }

    Sensor_Box::~Sensor_Box() {
        this->remove_child(&this->_down_left_sensor);
        this->remove_child(&this->_down_right_sensor);
    }

    void Sensor_Box::_update_sensor() {
        this->_down_left_sensor.set_position(Vector2(-this->_width,0.0f));
        this->_down_left_sensor.set_target_position(Vector2(0.0f,this->_height+this->_down_y_offset));

        this->_down_right_sensor.set_position(Vector2(this->_width,0.0f));
        this->_down_right_sensor.set_target_position(Vector2(0.0f,this->_height+this->_down_y_offset));

        this->_mid_left_sensor.set_position(Vector2(0.0f,-this->_mid_x_offset));
        this->_mid_left_sensor.set_target_position(Vector2((-this->_width)-3.0f,0.0f));

        this->_mid_right_sensor.set_position(Vector2(0.0f,-this->_mid_x_offset));
        this->_mid_right_sensor.set_target_position(Vector2((this->_width)+3.0f,0.0f));

        this->_up_left_sensor.set_position(Vector2(-this->_width,0.0f));
        this->_up_left_sensor.set_target_position(Vector2(0,-this->_height));

        this->_up_right_sensor.set_position(Vector2(this->_width,0.0f));
        this->_up_right_sensor.set_target_position(Vector2(0,-this->_height));
    }

    void Sensor_Box::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_height"),&Sensor_Box::get_height);
        ClassDB::bind_method(D_METHOD("set_height"),&Sensor_Box::set_height);
        ClassDB::bind_method(D_METHOD("get_width"),&Sensor_Box::get_width);
        ClassDB::bind_method(D_METHOD("set_width"),&Sensor_Box::set_width);

        ClassDB::bind_method(D_METHOD("get_mid_x_offset"),&Sensor_Box::get_mid_x_offset);
        ClassDB::bind_method(D_METHOD("set_mid_x_offset"),&Sensor_Box::set_mid_x_offset);

        ClassDB::bind_method(D_METHOD("get_down_y_offset"),&Sensor_Box::get_down_y_offset);
        ClassDB::bind_method(D_METHOD("set_down_y_offset"),&Sensor_Box::set_down_y_offset);

        ClassDB::add_property("Sensor_Box",PropertyInfo(Variant::FLOAT,"Height"),"set_height","get_height");
        ClassDB::add_property("Sensor_Box",PropertyInfo(Variant::FLOAT,"Width"),"set_width","get_width");

        ClassDB::add_property("Sensor_Box",PropertyInfo(Variant::FLOAT,"Middle Sensor X offset"),"set_mid_x_offset","get_mid_x_offset");
        ClassDB::add_property("Sensor_Box",PropertyInfo(Variant::FLOAT,"Down Sensor Y offset"),"set_down_y_offset","get_down_y_offset");
    }

    void Sensor_Box::set_width(float width) {
        this->_width = width;
        this->_update_sensor();
    }

    void Sensor_Box::set_height(float height) {
        this->_height = height;
        this->_update_sensor();
    }

    void Sensor_Box::set_mid_x_offset(float offset) {
        this->_mid_x_offset = offset;
        this->_update_sensor();
    }

    void Sensor_Box::set_down_y_offset(float offset) {
        this->_down_y_offset = offset;
        this->_update_sensor();
    }

    void Sensor_Box::set_down_enabled(bool statement) {
        this->_down_left_sensor.set_enabled(statement);
        this->_down_right_sensor.set_enabled(statement);
    }

    void Sensor_Box::set_up_enabled(bool statment) {
        this->_up_left_sensor.set_enabled(statment);
        this->_up_right_sensor.set_enabled(statment);
    }

    float Sensor_Box::get_width() const {
        return this->_width;
    }

    float Sensor_Box::get_height() const {
        return this->_height;
    }

    float Sensor_Box::get_mid_x_offset() const {
        return this->_mid_x_offset;
    }

    float Sensor_Box::get_down_y_offset() const {
        return this->_down_y_offset;
    }

    RayCast2D & Sensor_Box::get_down_left() {
        return this->_down_left_sensor;
    }

    RayCast2D & Sensor_Box::get_down_right() {
        return this->_down_right_sensor;
    }

    RayCast2D & Sensor_Box::get_mid_left() {
        return this->_mid_left_sensor;
    }

    RayCast2D & Sensor_Box::get_mid_right() {
        return this->_mid_right_sensor;
    }

    RayCast2D & Sensor_Box::get_up_left() {
        return this->_up_left_sensor;
    }

    RayCast2D & Sensor_Box::get_up_right() {
        return this->_up_right_sensor;
    }

    bool Sensor_Box::is_down_colliding() const {
        return this->_down_left_sensor.is_colliding() || this->_down_right_sensor.is_colliding();
    }

    bool Sensor_Box::is_left_colliding() const {
        return this->_mid_left_sensor.is_colliding();
    }

    bool Sensor_Box::is_right_colliding() const {
        return this->_mid_right_sensor.is_colliding();
    }

    bool Sensor_Box::is_up_colliding() const {
        return this->_up_left_sensor.is_colliding() || this->_up_right_sensor.is_colliding();
    }

    bool Sensor_Box::is_mid_colliding() const {
        return this->_mid_left_sensor.is_colliding() || this->_mid_right_sensor.is_colliding();
    }

    void Sensor_Box::_process(double delta) {
        
    }
}