#include "Ground.hpp"

#include "../../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    GroundPhysic::GroundPhysic(PlayerPhysic & parent,PlayerPhysicData & data,float acceleration,float deceleration,float friction,float top_speed,float jump_force)
    : _parent(&parent),
      _data(&data),
      _ACCELERATION_SPEED(acceleration),
      _DECELERATION_SPEED(deceleration),
      _FRICTION_SPEED(friction),
      _TOP_SPEED(top_speed),
      _JUMP_FORCE(jump_force),
      _control_lock_timer(0),
      _control_slop_timer(0) {
        
    }

    void GroundPhysic::apply(const Input & input,double dt) {
        if(this->_parent != nullptr && this->_data != nullptr) {
            this->update_ground_speed();
        
            this->check_jumping(input);
            this->check_inputs(input);
                
            this->manage_sensor();

            this->check_wall_sensor();
            this->update_position(dt);
            
            this->check_ground_sensor();
            this->check_top_sensor();

            this->check_falling_clipping();
        }
    }

    void GroundPhysic::manage_sensor() {
        if(this->_data->is_jumping()) {
            this->_parent->get_v_sensor().set_down_enabeled(false);
            this->_parent->get_v_sensor().set_top_enabeled(true);
        }
        else {
            this->_parent->get_v_sensor().set_down_enabeled(true);
            this->_parent->get_v_sensor().set_top_enabeled(false);
        }
    }

    void GroundPhysic::update_position(double dt) {
        if(!this->_data->is_jumping()) {
            this->_data->set_speed_x(this->_data->get_ground_speed() *  cos(Math::deg_to_rad(this->_data->get_ground_angle())));
            this->_data->set_speed_y(this->_data->get_ground_speed() * -sin(Math::deg_to_rad(this->_data->get_ground_angle())));
        }

        if(this->_data->get_ground_speed() != 0.0f) {
            UtilityFunctions::print(this->_data->get_ground_speed(),",",this->_data->get_speed(),",j:",this->_data->is_jumping(),",ga:",this->_data->get_ground_angle());
        }

        this->_parent->set_position(this->_parent->get_position() + this->_data->get_speed());
    }

    void GroundPhysic::update_ground_speed() {
        this->_data->add_ground_speed(-GroundPhysic::SLOPE_FACTOR_NORMAL * sin(Math::deg_to_rad(this->_data->get_ground_angle())));
    }

    void GroundPhysic::check_jumping(const Input & input) {
        if(input.is_action_pressed("ui_select") && this->_data->can_jump()) {
            this->jump();
        }
    }

    void GroundPhysic::check_inputs(const Input & input) {
        if(this->_control_lock_timer == 0) {
            if(input.is_action_pressed("ui_left")) {
                this->move_left();
            } 
            
            if(input.is_action_pressed("ui_right")) {
                this->move_right();
            }

            if(!input.is_action_pressed("ui_left") && !input.is_action_pressed("ui_right")) {
                this->_data->add_ground_speed(-std::min(std::abs(this->_data->get_ground_speed()),this->_FRICTION_SPEED) * Math::sign(this->_data->get_ground_speed()));
            }
        } 
    }

    void GroundPhysic::check_wall_sensor() {
        if(static_cast<int>(this->_data->get_ground_angle())%90 == 0) {
            this->_parent->get_h_sensor().set_position(this->_data->get_speed());
            if(this->_parent->get_h_sensor().is_right_colliding() && this->_data->get_ground_speed() >= 0.0f) {
                this->_data->set_ground_speed(0.0f);

                Vector2 local = this->_parent->get_h_sensor().to_local(this->_parent->get_h_sensor().get_mid_right().get_collision_point());

                if(local.x > this->_parent->get_h_sensor().get_right_width()) {
                    this->_parent->move_local_x(local.x-(this->_parent->get_h_sensor().get_right_width()));
                }
                else {
                    this->_parent->move_local_x(-((this->_parent->get_h_sensor().get_right_width())-local.x));
                }            
            }

            if(this->_parent->get_h_sensor().is_left_colliding() && this->_data->get_ground_speed() <= 0.0f) {
                this->_data->set_ground_speed(0.0f);

                Vector2 local = this->_parent->to_local(this->_parent->get_h_sensor().get_mid_left().get_collision_point());

                if(local.x > this->_parent->get_h_sensor().get_left_width()) {
                    this->_parent->move_local_x(local.x+(this->_parent->get_h_sensor().get_left_width()));
                }
                else {
                    this->_parent->move_local_x(((this->_parent->get_h_sensor().get_left_width())+local.x));
                }
            }
        }
    }

    void GroundPhysic::check_ground_sensor() {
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

        if(this->_parent->get_v_sensor().is_down_colliding() && !this->_data->is_jumping()) {
            Vector2 global;

            if(this->_parent->get_v_sensor().is_colliding() && this->_parent->get_v_sensor().get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_parent->get_v_sensor().get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_parent->get_v_sensor().get_down_right().get_collision_point()).y ? 
                         this->_parent->get_v_sensor().get_down_left().get_collision_point() : this->_parent->get_v_sensor().get_down_right().get_collision_point();  
            }
            else {
                global = this->_parent->get_v_sensor().get_down_left().is_colliding() ? 
                         this->_parent->get_v_sensor().get_down_left().get_collision_point() : this->_parent->get_v_sensor().get_down_right().get_collision_point();
            }
            
            this->set_ground_angle(get_tilemap_slope(this->_parent->get_node<TileMap>(this->_data->get_tileset()),global));
            Vector2 local = this->_parent->get_v_sensor().to_local(global);
            
            if(local.y > this->_parent->get_v_sensor().get_down_height()) {
                this->_parent->move_local_y(local.y-this->_parent->get_v_sensor().get_down_height());
            }

            if(local.y < this->_parent->get_v_sensor().get_down_height()) {
                this->_parent->move_local_y(-(this->_parent->get_v_sensor().get_down_height()-local.y));
            } 

            this->_data->set_can_jump(true);
        }
        else {
            UtilityFunctions::print("Ground->Air");
            this->_data->set_grounded(false);
        }
    }

    void GroundPhysic::check_top_sensor() {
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
            
            Vector2 local = this->_parent->get_v_sensor().to_local(global);
            
            if(local.y > this->_parent->get_v_sensor().get_top_height()) {
                this->_parent->move_local_y(-(local.y+this->_parent->get_v_sensor().get_top_height()));
            }
            
            if(local.y < this->_parent->get_v_sensor().get_top_height()) {
                this->_parent->move_local_y(local.y+this->_parent->get_v_sensor().get_top_height());
            } 
        }
    }

    void GroundPhysic::check_falling_clipping() {
        if(this->_control_lock_timer == 0) {
            if(this->_data->get_ground_angle() >= GroundPhysic::SLIPPING_FALLING && this->_data->get_ground_angle() <= 315.0f && Math::abs(this->_data->get_ground_speed()) < 2.5f) {
                this->_data->set_ground_speed(0.0f);
                this->_control_lock_timer = GroundPhysic::CONTROL_LOCK_TIME_FULL;
                this->_data->set_grounded(false);
                
                this->set_ground_angle(0.0f);
            }
        }
        else {
            --this->_control_lock_timer;
        }
    }

    void GroundPhysic::jump() {
        this->_data->set_jumping(true);
        this->_data->set_can_jump(false);
        this->_data->add_speed(-(this->_JUMP_FORCE * sin(Math::deg_to_rad(this->_data->get_ground_angle()))),-(this->_JUMP_FORCE * cos(Math::deg_to_rad(this->_data->get_ground_angle()))));
        this->_data->set_ground_angle(0.0f);
        this->_data->set_mode(PhysicMode::FLOOR);
        this->_parent->set_rotation_degrees(0.0f);
    }

    void GroundPhysic::set_ground_angle(float angle) {

        PhysicMode mode = Angle_To_Mode_Ground(this->_data->get_ground_angle());

        if(this->_control_slop_timer >= GroundPhysic::CONTROL_SLOP_TIME_FULL && mode != this->_data->get_mode()) {
            this->_data->set_mode(mode);
            this->_parent->set_rotation_degrees(mode);
            this->_parent->get_h_sensor().set_global_rotation_degrees(Angle_To_Mode_Wall(mode));
            this->_control_slop_timer = 0;
        }
        else if(this->_control_slop_timer < GroundPhysic::CONTROL_SLOP_TIME_FULL) {
            ++this->_control_slop_timer;
        }

        this->_data->set_ground_angle(angle);
        if(angle == 0.0f) {
            this->_data->set_ground_angle(-this->_data->get_mode());
        }   
    }

    void GroundPhysic::move_left() {
        if(this->_data->get_ground_speed() > 0) {
            this->_data->add_ground_speed(-this->_DECELERATION_SPEED);
            if(this->_data->get_ground_speed() <= 0.0f) {
                this->_data->set_ground_speed(-0.5f);
            }
        }
        else if(this->_data->get_ground_speed() > -this->_TOP_SPEED) {
            this->_data->add_ground_speed(-this->_ACCELERATION_SPEED);
            if(this->_data->get_ground_angle() <= -this->_TOP_SPEED) {
                this->_data->set_ground_speed(-this->_TOP_SPEED);
            }
        }
    }

    void GroundPhysic::move_right() {
        if(this->_data->get_ground_speed() < 0) {
            this->_data->add_ground_speed(this->_DECELERATION_SPEED);
            if(this->_data->get_ground_speed() >= 0) {
                this->_data->set_ground_speed(0.5f);
            }
        }
        else if(this->_data->get_ground_speed() < this->_TOP_SPEED) {
            this->_data->add_ground_speed(this->_ACCELERATION_SPEED);
            if(this->_data->get_ground_speed() >= this->_TOP_SPEED) {
                this->_data->set_ground_speed(this->_TOP_SPEED);
            }
        }
    }
}