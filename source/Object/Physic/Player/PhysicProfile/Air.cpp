#include "Air.hpp"

#include "../../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {

    AirPhysic::AirPhysic(PlayerPhysic & parent,PlayerPhysicData & data,float acceleration,float gravity_force,float top_speed)
    : _parent(&parent),
      _data(&data),
      _ACCELERATION_SPEED(acceleration),
      _GRAVITY_FORCE(gravity_force),
      _TOP_SPEED(top_speed) {

    }

    void AirPhysic::apply(const Input & input,double dt) {
        this->check_jumping(input);
        this->check_inputs(input);

        this->apply_air_drag();

        this->update_position();

        this->apply_gravity();

        this->_data->set_ground_speed(0.0f);
        this->_data->set_ground_angle(0.0f);
        this->_data->set_mode(PhysicMode::FLOOR);

        this->set_ground_angle(0.0f);

        this->_parent->set_rotation_degrees(0.0f);

        this->manage_sensor();

        this->check_wall_sensor();
        this->check_ground_sensor();
        this->check_top_sensor();
    }

    void AirPhysic::set_data(PlayerPhysicData & data) {
        this->_data = &data;
    }

    void AirPhysic::manage_sensor() {
        if(this->_data->is_jumping() || this->_data->get_speed().y < 0.0f) {
            this->_parent->get_v_sensor().set_down_enabeled(false);
        }
        else {
            this->_parent->get_v_sensor().set_down_enabeled(true);
        }
    }

    void AirPhysic::update_position() {
        this->_parent->set_position(this->_parent->get_position() + this->_data->get_speed());
    }

    void AirPhysic::apply_air_drag() {
        if(this->_data->get_speed().y < 0 && this->_data->get_speed().y > -4) {
            this->_data->add_speed_x(-((this->_data->get_speed().x/0.125) / 256));
        }
    }

    void AirPhysic::apply_gravity() {
        this->_data->add_speed_y(this->_GRAVITY_FORCE);
        if(this->_data->get_speed().y > 16.0f) {
            this->_data->add_speed_y(16.0f);
        }
    }

    void AirPhysic::check_jumping(const Input & input) {
        if(!input.is_action_pressed("ui_select") && this->_data->is_jumping()) {
            if(this->_data->get_speed().y < -4.0f) {
                this->_data->set_speed_y(-4.0f);
            }
            this->_data->set_jumping(false);
        }
    }

    void AirPhysic::check_inputs(const Input & input) {
        if(input.is_action_pressed("ui_left")) {
            this->move_left();
        }

        if(input.is_action_pressed("ui_right")) {
            this->move_right();
        }
    }

    //TODO
    void AirPhysic::check_wall_sensor() {
        this->_parent->get_h_sensor().set_position(this->_data->get_speed());
            
        if(this->_parent->get_h_sensor().is_right_colliding() && this->_data->get_speed().x > 0.0f) {
            this->_data->set_speed_x(0.0f);

            Vector2 local = this->_parent->to_local(this->_parent->get_h_sensor().get_mid_right().get_collision_point());

            if(local.x > this->_parent->get_h_sensor().get_right_width()) {
                this->_parent->move_local_x(local.x-(this->_parent->get_h_sensor().get_right_width()));
            }
            else {
                this->_parent->move_local_x(-((this->_parent->get_h_sensor().get_right_width())-local.x));
            }
        }

        if(this->_parent->get_h_sensor().is_left_colliding() && this->_data->get_speed().x < 0.0f) {
            this->_data->set_speed_x(0.0f);

            Vector2 local = this->_parent->to_local(this->_parent->get_h_sensor().get_mid_left().get_collision_point());

            if(local.x > this->_parent->get_h_sensor().get_left_width()) {
                this->_parent->move_local_x(local.x+(this->_parent->get_h_sensor().get_left_width()));
            }
            else {
                this->_parent->move_local_x(((this->_parent->get_h_sensor().get_left_width())+local.x));
            }
        }

        this->_parent->get_h_sensor().set_position(Vector2(0.0f,0.0f));
    }

    //TODO
    void AirPhysic::check_top_sensor() {
        if(this->_parent->get_v_sensor().is_top_colliding()) {
            if(this->_data->get_speed().y < 0.0f) {
                this->_data->set_speed_y(0.0f);
            }

            if(this->_data->is_jumping()) {
                this->_data->set_jumping(false);
            }

            Vector2 global;

            if(this->_parent->get_v_sensor().get_top_left().is_colliding() && this->_parent->get_v_sensor().get_top_right().is_colliding()) {
                global = this->_parent->to_local(this->_parent->get_v_sensor().get_top_left().get_collision_point()).y >= this->_parent->to_local(this->_parent->get_v_sensor().get_top_right().get_collision_point()).y ? 
                        this->_parent->get_v_sensor().get_top_left().get_collision_point() : this->_parent->get_v_sensor().get_top_right().get_collision_point();  
            }
            else {
                global = this->_parent->get_v_sensor().get_top_left().is_colliding() ? 
                 this->_parent->get_v_sensor().get_top_left().get_collision_point() : this->_parent->get_v_sensor().get_top_right().get_collision_point();
            }
            
            Vector2 local = this->_parent->to_local(global);
            local.y = Math::abs(local.y);

            if(local.y < this->_parent->get_v_sensor().get_top_height()) {
                this->_parent->move_local_y(this->_parent->get_v_sensor().get_down_height()-local.y);
            }
        }
    }

    //TODO
    void AirPhysic::check_ground_sensor() {
        //! ******************
        {
            if(this->_parent->get_h_sensor().get_mid_right().is_colliding() && this->_parent->get_v_sensor().get_top_right().is_colliding() ) {
                this->_parent->get_v_sensor().enable_right(false);
            }
            else {
                this->_parent->get_v_sensor().enable_right(true);
            }

            if(this->_parent->get_h_sensor().get_mid_left().is_colliding() && this->_parent->get_v_sensor().get_top_left().is_colliding()) {
                this->_parent->get_v_sensor().enable_left(false);
            }
            else {
                this->_parent->get_v_sensor().enable_left(true);
            }
        }
        //! ******************

        if(this->_parent->get_v_sensor().is_down_colliding()) {
            Vector2 global;

            if(this->_parent->get_v_sensor().get_down_left().is_colliding() && this->_parent->get_v_sensor().get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_parent->get_v_sensor().get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_parent->get_v_sensor().get_down_right().get_collision_point()).y ? 
                        this->_parent->get_v_sensor().get_down_left().get_collision_point() : this->_parent->get_v_sensor().get_down_right().get_collision_point();  
            }
            else {
                global = this->_parent->get_v_sensor().get_down_left().is_colliding() ? 
                  this->_parent->get_v_sensor().get_down_left().get_collision_point() : this->_parent->get_v_sensor().get_down_right().get_collision_point();
            }

            Vector2 local = this->_parent->to_local(global);

            this->set_ground_angle(get_tilemap_slope(this->_parent->get_node<TileMap>(this->_data->get_tileset()),global));

            if((this->_data->get_ground_angle() <= 23.0f && this->_data->get_ground_angle() >= 0.0f) || (this->_data->get_ground_angle() <= 360.0f && this->_data->get_ground_angle() >= 339.0f)) {
                this->_data->set_ground_speed(this->_data->get_speed().x);
            }
            else if((this->_data->get_ground_angle() <= 45.0f && this->_data->get_ground_angle() > 23.0f) || (this->_data->get_ground_angle() < 339.0f && this->_data->get_ground_angle() >= 316)) {
                this->_data->set_ground_speed(this->_data->get_speed().y * 0.5f * -Math::sign(Math::deg_to_rad(this->_data->get_ground_angle())));
            }
            else {
                this->_data->set_ground_speed(this->_data->get_speed().y * -Math::sign(sin(Math::deg_to_rad(this->_data->get_ground_angle()))));
            }   

            if(local.y > this->_parent->get_v_sensor().get_down_height()) {
                this->_parent->move_local_y(local.y-this->_parent->get_v_sensor().get_down_height());
            }

            if(local.y < this->_parent->get_v_sensor().get_down_height()) {
                this->_parent->move_local_y(-(this->_parent->get_v_sensor().get_down_height()-local.y));
            } 
            
            this->_data->set_jumping(false);
            this->_data->set_grounded(true);

            this->_data->set_speed_y(0.0f);
        }
    }

    void AirPhysic::move_left() {
        this->_data->add_speed_x(-this->_ACCELERATION_SPEED);
        if(this->_data->get_speed().x < -this->_TOP_SPEED) {
            this->_data->set_speed_x(-this->_TOP_SPEED);
        }
    }

    void AirPhysic::move_right() {
        this->_data->add_speed_x(this->_ACCELERATION_SPEED);
        if(this->_data->get_speed().x > this->_TOP_SPEED) {
            this->_data->set_speed_x(this->_TOP_SPEED);
        }
    }

    void AirPhysic::set_ground_angle(float angle) {
        PhysicMode mode = Angle_To_Mode_Ground(this->_data->get_ground_angle());
        
        this->_data->set_mode(mode);
        this->_parent->set_rotation_degrees(mode);
        this->_parent->get_h_sensor().set_global_rotation_degrees(Angle_To_Mode_Wall(this->_data->get_ground_angle()));

        this->_data->set_ground_angle(angle);
        if(this->_data->get_ground_angle() == 0.0f) {
            this->_data->set_ground_angle((float)-mode);
        }
    }
}