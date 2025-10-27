#include "GroundPhysic.hpp"

#include "../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    GroundPhysic::GroundPhysic(Node2D * parent,PhysicData & data,HorizontalSensorBox & h_box,VerticalSensorBox & v_box) 
    : _parent(parent),_data(&data),_h_sensor(&h_box),_v_sensor(&v_box),_control_lock_timer(0),_slope_lock_timer(0) {

    }

    GroundPhysic::~GroundPhysic() {

    }

    void GroundPhysic::apply(const Input & input) {
        this->update_ground_speed();
        
        this->check_jumping(input);
        this->check_inputs(input);
        
        this->manage_sensor();

        this->check_wall_sensor();
        this->update_position();
    
        this->check_ground_sensor();
        this->check_top_sensor();

        this->check_falling_clipping();
    }

    void GroundPhysic::manage_sensor() {
        if(this->_data->jumping) {
            this->_v_sensor->set_down_enabeled(false);
            this->_v_sensor->set_top_enabeled(true);
        }
        else {
            this->_v_sensor->set_down_enabeled(true);
            this->_v_sensor->set_top_enabeled(false);
        }
    }

    void GroundPhysic::update_position() {
        if(!this->_data->jumping) {
            this->_data->speed.x = this->_data->ground_speed *  cos(Math::deg_to_rad(this->_data->ground_angle));
            this->_data->speed.y = this->_data->ground_speed * -sin(Math::deg_to_rad(this->_data->ground_angle));
        }

        this->_parent->set_position(this->_parent->get_position() + this->_data->speed);
    }

    void GroundPhysic::update_ground_speed() {
        this->_data->ground_speed -= GroundPhysic::SLOPE_FACTOR_NORMAL * sin(Math::deg_to_rad(this->_data->ground_angle));
    }

    void GroundPhysic::check_jumping(const Input & input) {
        if(input.is_action_pressed("ui_select") && this->_data->can_jump) {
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
                this->_data->ground_speed -= std::min(std::abs(this->_data->ground_speed),(float)GroundPhysic::FRICTION_SPEED) * Math::sign(this->_data->ground_speed);
            }
        } 
    }

    //TODO
    void GroundPhysic::check_wall_sensor() {
        if(static_cast<int>(this->_data->ground_angle)%90 == 0) {
            this->_h_sensor->set_position(this->_data->speed);
            if(this->_h_sensor->is_right_colliding() && this->_data->ground_speed >= 0.0f) {
                this->_data->ground_speed = 0.0f;

                Vector2 local = this->_h_sensor->to_local(this->_h_sensor->get_mid_right().get_collision_point());

                if(local.x > this->_h_sensor->get_right_width()) {
                    this->_parent->move_local_x(local.x-(this->_h_sensor->get_right_width()));
                }
                else {
                    this->_parent->move_local_x(-((this->_h_sensor->get_right_width())-local.x));
                }            
            }

            if(this->_h_sensor->is_left_colliding() && this->_data->ground_speed <= 0.0f) {
                this->_data->ground_speed = 0.0f;

                Vector2 local = this->_parent->to_local(this->_h_sensor->get_mid_left().get_collision_point());

                if(local.x > this->_h_sensor->get_left_width()) {
                    this->_parent->move_local_x(local.x+(this->_h_sensor->get_left_width()));
                }
                else {
                    this->_parent->move_local_x(((this->_h_sensor->get_left_width())+local.x));
                }
            }
        }
    }

    void GroundPhysic::check_ground_sensor() {
        //! ******************
        {
            if(this->_h_sensor->get_mid_right().is_colliding() && this->_v_sensor->get_top_right().is_colliding() ) {
                this->_v_sensor->enable_right(false);
            }
            else {
                this->_v_sensor->enable_right(true);
            }

            if(this->_h_sensor->get_mid_left().is_colliding() && this->_v_sensor->get_top_left().is_colliding()) {
                this->_v_sensor->enable_left(false);
            }
            else {
                this->_v_sensor->enable_left(true);
            }
        }
        //! ******************

        if(this->_v_sensor->is_down_colliding() && !this->_data->jumping) {
            Vector2 global;

            if(this->_v_sensor->get_down_left().is_colliding() && this->_v_sensor->get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_v_sensor->get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_v_sensor->get_down_right().get_collision_point()).y ? 
                         this->_v_sensor->get_down_left().get_collision_point() : this->_v_sensor->get_down_right().get_collision_point();  
            }
            else {
                global = this->_v_sensor->get_down_left().is_colliding() ? 
                         this->_v_sensor->get_down_left().get_collision_point() : this->_v_sensor->get_down_right().get_collision_point();
            }
            
            this->set_ground_angle(get_tilemap_slope(this->_parent->get_node<TileMap>(this->_data->tileset),global));
            Vector2 local = this->_v_sensor->to_local(global);
            
            if(local.y > this->_v_sensor->get_down_height()) {
                this->_parent->move_local_y(local.y-this->_v_sensor->get_down_height());
            }

            if(local.y < this->_v_sensor->get_down_height()) {
                this->_parent->move_local_y(-(this->_v_sensor->get_down_height()-local.y));
            } 

            this->_data->can_jump = true;
        }
        else {
            UtilityFunctions::print("Ground->Air");
            this->_data->grounded = false;
        }
    }

    void GroundPhysic::check_top_sensor() {
        if(this->_v_sensor->is_top_colliding()) {
            if(this->_data->speed.y < 0.0f) {
                this->_data->speed.y = 0.0f;
            }

            if(this->_data->jumping) {
                this->_data->jumping = false;
            }

            Vector2 global;

            if(this->_v_sensor->get_top_left().is_colliding() && this->_v_sensor->get_top_right().is_colliding()) {
                global = this->_parent->to_local(this->_v_sensor->get_top_left().get_collision_point()).y >= this->_parent->to_local(this->_v_sensor->get_top_right().get_collision_point()).y ? 
                         this->_v_sensor->get_top_left().get_collision_point() : this->_v_sensor->get_top_right().get_collision_point();  
            }
            else {
                global = this->_v_sensor->get_top_left().is_colliding() ? 
                         this->_v_sensor->get_top_left().get_collision_point() : this->_v_sensor->get_top_right().get_collision_point();
            }
            
            Vector2 local = this->_v_sensor->to_local(global);
            
            if(local.y > this->_v_sensor->get_top_height()) {
                this->_parent->move_local_y(-(local.y+this->_v_sensor->get_top_height()));
            }
            
            if(local.y < this->_v_sensor->get_top_height()) {
                this->_parent->move_local_y(local.y+this->_v_sensor->get_top_height());
            } 
        }
    }

    void GroundPhysic::check_falling_clipping() {
        if(this->_control_lock_timer == 0) {
            if(this->_data->ground_angle >= GroundPhysic::SLIPPING_FALLING && this->_data->ground_angle <= 315.0f && Math::abs(this->_data->ground_speed) < 2.5f) {
                this->_data->ground_speed = 0.0f;
                this->_control_lock_timer = GroundPhysic::CONTROL_LOCK_TIME_FULL;
                this->_data->grounded = false;
                
                this->set_ground_angle(0.0f);
            }
        }
        else {
            --this->_control_lock_timer;
        }
    }

    void GroundPhysic::jump() {
        this->_data->jumping = true;
        this->_data->can_jump = false;
        this->_data->speed -= Vector2(GroundPhysic::JUMP_FORCE * sin(Math::deg_to_rad(this->_data->ground_angle)),GroundPhysic::JUMP_FORCE * cos(Math::deg_to_rad(this->_data->ground_angle)));
        this->_data->ground_angle = 0.0f;
        this->_data->mode = PhysicMode::FLOOR;
        this->_parent->set_rotation_degrees(this->_data->mode);
    }

    void GroundPhysic::set_ground_angle(float angle) {

        PhysicMode mode = Angle_To_Mode_Ground(this->_data->ground_angle);

        if(this->_slope_lock_timer >= GroundPhysic::CONTROL_SLOP_TIME_FULL && mode != this->_data->mode) {
            this->_data->mode = mode;
            this->_parent->set_rotation_degrees(this->_data->mode);
            this->_h_sensor->set_global_rotation_degrees(Angle_To_Mode_Wall(this->_data->mode));
            this->_slope_lock_timer = 0;
        }
        else if(this->_slope_lock_timer < GroundPhysic::CONTROL_SLOP_TIME_FULL) {
            ++this->_slope_lock_timer;
        }

        this->_data->ground_angle = angle;
        if(this->_data->ground_angle == 0.0f) {
            this->_data->ground_angle = (float)-this->_data->mode;
        }   
    }

    void GroundPhysic::move_left() {
        if(this->_data->ground_speed > 0) {
            this->_data->ground_speed -= GroundPhysic::DECELERATION_SPEED;
            if(this->_data->ground_speed <= 0.0f) {
                this->_data->ground_speed = -0.5f;
            }
        }
        else if(this->_data->ground_speed > -GroundPhysic::TOP_SPEED) {
            this->_data->ground_speed -= GroundPhysic::ACCELERATION_SPEED;
            if(this->_data->ground_speed <= -GroundPhysic::TOP_SPEED) {
                this->_data->ground_speed = -GroundPhysic::TOP_SPEED;
            }
        }
    }

    void GroundPhysic::move_right() {
        if(this->_data->ground_speed < 0) {
            this->_data->ground_speed += GroundPhysic::DECELERATION_SPEED;
            if(this->_data->ground_speed >= 0) {
                this->_data->ground_speed = 0.5f;
            }
        }
        else if(this->_data->ground_speed < GroundPhysic::TOP_SPEED) {
            this->_data->ground_speed += GroundPhysic::ACCELERATION_SPEED;
            if(this->_data->ground_speed >= GroundPhysic::TOP_SPEED) {
                this->_data->ground_speed = GroundPhysic::TOP_SPEED;
            }
        }
    }
}