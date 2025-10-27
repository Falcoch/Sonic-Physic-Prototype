#include "GroundPhysic.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/classes/animated_sprite2d.hpp"

namespace godot {
    GroundPhysic::GroundPhysic(Node2D * parent,PhysicData * d,SensorBox * sb)
    : _parent(parent),_sensors(sb),_data(d),_control_lock_timer(0) {
        UtilityFunctions::print(this->_sensors->get_down_offset());
    }

    GroundPhysic::~GroundPhysic() {

    }

    const SensorBox & GroundPhysic::get_sensors() const {
        return *this->_sensors;
    }

    const PhysicData & GroundPhysic::get_data() const {
        return *this->_data;
    }

    void GroundPhysic::apply(const Input & input) {
        this->update_ground_speed(); //? 3.

        //*UtilityFunctions::print("0. Begin : ",this->_data->speed);

        this->check_jumping(input); //? 4.

        //*UtilityFunctions::print("1. Jumping : ",this->_data->speed);

        this->check_inputs(input); //? 5.

        //*UtilityFunctions::print("2. Inputs : ",this->_data->speed);

        this->manage_sensor(); //? 6.1

        //*UtilityFunctions::print("3. Sensor Manage : ",this->_data->speed);

        this->check_wall_sensor(); //? 6.2 -- Il Faut ajouter la speed X et Y car pas encore ajouter la pos
        
        //*UtilityFunctions::print("4. Wall Sesnor : ",this->_data->speed);

        this->update_position(); //? 11.

        //*UtilityFunctions::print("5. Update Position : ",this->_data->speed);
        
        this->check_ground_sensor(); //? 13. 
        this->check_top_sensor();

        this->check_falling_clipping(); //? 14.

        //*UtilityFunctions::print("6. Check Ground Sensor : ",this->_data->speed);
        //*UtilityFunctions::print("------------");

        //*UtilityFunctions::print(this->_sensors->get_mid_right().get_global_rotation_degrees(),"/",this->_sensors->get_down_right().get_global_rotation_degrees());
    }

    void GroundPhysic::manage_sensor() {
        if(this->_data->ground_speed >= 0.0f) {
            this->_sensors->set_mid_right_enabled(true);
            this->_sensors->set_mid_left_enabled(false);
        } 
        else {
            this->_sensors->set_mid_left_enabled(true);
            this->_sensors->set_mid_right_enabled(false);
        }
        
        if(this->_data->jumping) {
            this->_sensors->set_down_enabled(false);
            this->_sensors->set_top_enabled(true);
        }
        else {
            this->_sensors->set_down_enabled(true);
            this->_sensors->set_top_enabled(false);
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
            this->_data->jumping = true;
            this->_data->can_jump = false;
            this->_data->speed -= Vector2(GroundPhysic::JUMP_FORCE * sin(Math::deg_to_rad(this->_data->ground_angle)),GroundPhysic::JUMP_FORCE * cos(Math::deg_to_rad(this->_data->ground_angle)));
            this->_data->ground_angle = 0.0f;
            this->_data->mode = PhysicMode::FLOOR;
            this->_parent->set_rotation_degrees(this->_data->mode);
        }
    }

    void GroundPhysic::check_inputs(const Input & input) {
        if(this->_control_lock_timer == 0) {
            if(input.is_action_pressed("ui_left")) {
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

            if(input.is_action_pressed("ui_right")) {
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

        if(!input.is_action_pressed("ui_left") && !input.is_action_pressed("ui_right")) {
            this->_data->ground_speed -= std::min(std::abs(this->_data->ground_speed),(float)GroundPhysic::FRICTION_SPEED) * Math::sign(this->_data->ground_speed);
        }
    }

    void GroundPhysic::check_wall_sensor() {
        this->_sensors->set_horizontal_position(this->_data->speed);
        
        if(static_cast<int>(this->_data->ground_angle)%90 == 0) {
            if(this->_sensors->is_mid_right_colliding() && this->_data->ground_speed >= 0.0f) {
                this->_data->ground_speed = 0.0f;
                UtilityFunctions::print("Wall R !");

                Vector2 local = this->_parent->to_local(this->_sensors->get_mid_right().get_collision_point());

                if(local.x > this->_sensors->get_width()) {
                    this->_parent->move_local_x(local.x-(this->_sensors->get_width()+this->_sensors->get_mid_right_offset()));
                }
                else {
                    this->_parent->move_local_x(-((this->_sensors->get_width()+this->_sensors->get_mid_right_offset())-local.x));
                }
            }

            if(this->_sensors->is_mid_left_colliding() && this->_data->ground_speed <= 0.0f) {
                this->_data->ground_speed = 0.0f;
                UtilityFunctions::print("Wall L !");

                Vector2 local = this->_parent->to_local(this->_sensors->get_mid_left().get_collision_point());

                if(local.x > this->_sensors->get_width()) {
                    this->_parent->move_local_x(local.x+(this->_sensors->get_width()+this->_sensors->get_mid_left_offset()));
                }
                else {
                    this->_parent->move_local_x(((this->_sensors->get_width()+this->_sensors->get_mid_right_offset())+local.x));
                }
            }
        }

        this->_sensors->set_horizontal_position(Vector2(0.0f,0.0f));
    }

    void GroundPhysic::check_ground_sensor() {
        if(this->_sensors->is_down_colliding() && !this->_data->jumping) {
            Vector2 global;

            if(this->_sensors->get_down_left().is_colliding() && this->_sensors->get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_sensors->get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_sensors->get_down_right().get_collision_point()).y ? 
                        this->_sensors->get_down_left().get_collision_point() : this->_sensors->get_down_right().get_collision_point();  
            }
            else {
                global = this->_sensors->get_down_left().is_colliding() ? 
                  this->_sensors->get_down_left().get_collision_point() : this->_sensors->get_down_right().get_collision_point();
            }
            
            this->set_ground_angle(GroundPhysic::get_tile_slope(global,this->_parent->get_node<TileMap>(this->_data->tileset)));
            Vector2 local = this->_parent->to_local(global);
            
            if(Math::round(local.y) > this->_sensors->get_height()) {
                this->_parent->move_local_y(local.y-this->_sensors->get_height());
            }

            if(Math::round(local.y) < this->_sensors->get_height()) {
                this->_parent->move_local_y(-(this->_sensors->get_height()-local.y));
            } 

            this->_data->can_jump = true;
        }
        else {
            this->_data->grounded = false;
        }
    }

    void GroundPhysic::check_top_sensor() {
        if(this->_sensors->is_top_colliding()) {
            if(this->_data->speed.y < 0.0f) {
                this->_data->speed.y = 0.0f;
            }

            if(this->_data->jumping) {
                this->_data->jumping = false;
            }

            Vector2 global;

            if(this->_sensors->get_top_left().is_colliding() && this->_sensors->get_top_right().is_colliding()) {
                global = this->_parent->to_local(this->_sensors->get_top_left().get_collision_point()).y >= this->_parent->to_local(this->_sensors->get_top_right().get_collision_point()).y ? 
                        this->_sensors->get_top_left().get_collision_point() : this->_sensors->get_top_right().get_collision_point();  
            }
            else {
                global = this->_sensors->get_top_left().is_colliding() ? 
                 this->_sensors->get_top_left().get_collision_point() : this->_sensors->get_top_right().get_collision_point();
            }
            
            Vector2 local = this->_parent->to_local(global);
            
            if(local.y > this->_sensors->get_height()) {
                this->_parent->move_local_y(-(local.y+this->_sensors->get_height()));
            }
            
            if(local.y < this->_sensors->get_height()) {
                this->_parent->move_local_y(local.y+this->_sensors->get_height());
            } 
        }
    }

    void GroundPhysic::set_ground_angle(float angle) {
        if(this->_data->ground_angle >= 46 && this->_data->ground_angle <= 134) {
            this->_data->mode = PhysicMode::RIGHT;
        }
        else if(this->_data->ground_angle >= 135 && this->_data->ground_angle <= 225) {
            this->_data->mode = PhysicMode::CEILLING;
        }
        else if(this->_data->ground_angle >= 226 && this->_data->ground_angle <= 314) {
            this->_data->mode = PhysicMode::LEFT;
        }
        else if(((this->_data->ground_angle >= 315 && this->_data->ground_angle <= 360) || (this->_data->ground_angle <= 45 && this->_data->ground_angle >= 0))) {
            this->_data->mode = PhysicMode::FLOOR;         
        }

        this->_parent->set_rotation_degrees(this->_data->mode);
        
        this->_data->ground_angle = angle;
        if(this->_data->ground_angle == 0.0f) {
            this->_data->ground_angle = (float)-this->_data->mode;
        } 
    }

    void GroundPhysic::check_falling_clipping() {
        if(this->_control_lock_timer == 0) {
            if(this->_data->ground_angle >= GroundPhysic::SLIPPING_FALLING && this->_data->ground_angle <= 315.0f && Math::abs(this->_data->ground_speed) < 2.5f) {
                this->_data->ground_speed = 0.0f;
                this->_data->ground_angle = 0.0f;
                this->_data->mode = PhysicMode::FLOOR;
                this->_data->grounded = false;

                this->_parent->set_rotation_degrees(0.0f);
                this->_control_lock_timer = 30;
            }
        }
        else {
            --this->_control_lock_timer;
        }
    }

    float GroundPhysic::get_tile_slope(const Vector2 & position,TileMap * tilemap) {
        if(tilemap != nullptr) {
            TileData * data = tilemap->get_cell_tile_data(0,tilemap->local_to_map(position));
            if(data != nullptr) {
                return std::abs(data->get_custom_data("Slope").operator float());
            }
        }
        return 0.0f;
    }
}