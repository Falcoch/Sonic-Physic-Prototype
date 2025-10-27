#include "AirPhysic.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/classes/animated_sprite2d.hpp"

namespace godot {
    AirPhysic::AirPhysic(Node2D * parent,PhysicData * d,SensorBox * sb)
    : _parent(parent),_sensors(sb),_data(d) {

    }

    AirPhysic::~AirPhysic() {

    }

    const SensorBox & AirPhysic::get_sensors() const {
        return *this->_sensors;
    }

    const PhysicData & AirPhysic::get_data() const {
        return *this->_data;
    }

    void AirPhysic::apply(const Input & input) {
        this->check_jumping(input); //? 1.
        this->check_inputs(input); //? 3.

        this->apply_air_drag(); //? 4.

        this->update_position(); //? 5.

        this->apply_gravity(); //? 7.

        this->_data->ground_speed = 0.0f;
        this->_data->ground_angle = 0.0f;
        this->_data->mode = PhysicMode::FLOOR;
        this->_parent->set_rotation_degrees(0.0f);

        this->manage_sensor(); //? 11.1

        this->check_wall_sensor(); //? 11.2
        this->check_ground_sensor(); //? 11.3
        this->check_top_sensor(); //? 11.3
        
    }

    void AirPhysic::manage_sensor() {
        this->_sensors->set_down_enabled(true);
        this->_sensors->set_top_enabled(true);
        this->_sensors->set_mid_enabled(true);
    }

    void AirPhysic::update_position() {
        this->_parent->set_position(this->_parent->get_position() + this->_data->speed);
    }

    void AirPhysic::apply_air_drag() {
        if(this->_data->speed.y < 0 && this->_data->speed.y > -4) {
            this->_data->speed.x -= ((this->_data->speed.x/0.125) / 256);
        }
    }

    void AirPhysic::apply_gravity() {
        this->_data->speed.y += AirPhysic::GRAVITY_FORCE;
        if(this->_data->speed.y > 16.0f) {
            this->_data->speed.y = 16.0f;
        }
    }

    void AirPhysic::check_jumping(const Input & input) {
        if(!input.is_action_pressed("ui_select") && this->_data->jumping) {
            if(this->_data->speed.y < -4.0f) {
                this->_data->speed.y = -4.0f;
            }
            this->_data->jumping = false;
        }
    }

    void AirPhysic::check_inputs(const Input & input) {
        if(input.is_action_pressed("ui_left")) {
            this->_data->speed.x -= AirPhysic::AIR_ACCELERATION_SPEED;
            if(this->_data->speed.x < -AirPhysic::TOP_SPEED) {
                this->_data->speed.x = -AirPhysic::TOP_SPEED;
            }
        }

        if(input.is_action_pressed("ui_right")) {
            this->_data->speed.x += AirPhysic::AIR_ACCELERATION_SPEED;
            if(this->_data->speed.x > AirPhysic::TOP_SPEED) {
                this->_data->speed.x = AirPhysic::TOP_SPEED;
            }
        }
    }
    
    void AirPhysic::check_wall_sensor() {
        
            if(this->_sensors->is_mid_right_colliding()) {
                this->_data->speed.x = 0.0f;

                Vector2 local = this->_parent->to_local(this->_sensors->get_mid_right().get_collision_point());

                if(local.x > this->_sensors->get_width()) {
                    this->_parent->move_local_x(local.x-(this->_sensors->get_width()+this->_sensors->get_mid_right_offset()));
                }
                else {
                    this->_parent->move_local_x(-((this->_sensors->get_width()+this->_sensors->get_mid_right_offset())-local.x));
                }
            }

            if(this->_sensors->is_mid_left_colliding()) {
                this->_data->speed.x = 0.0f;

                Vector2 local = this->_parent->to_local(this->_sensors->get_mid_left().get_collision_point());

                if(local.x > this->_sensors->get_width()) {
                    this->_parent->move_local_x(local.x+(this->_sensors->get_width()+this->_sensors->get_mid_left_offset()));
                }
                else {
                    this->_parent->move_local_x(((this->_sensors->get_width()+this->_sensors->get_mid_right_offset())+local.x));
                }
            }
        
    }

    void AirPhysic::check_top_sensor() {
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

    void AirPhysic::check_ground_sensor() {
        this->_sensors->set_position(this->_data->speed);
        if(this->_sensors->is_down_colliding()) {
            Vector2 global;

            if(this->_sensors->get_down_left().is_colliding() && this->_sensors->get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_sensors->get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_sensors->get_down_right().get_collision_point()).y ? 
                        this->_sensors->get_down_left().get_collision_point() : this->_sensors->get_down_right().get_collision_point();  
            }
            else {
                global = this->_sensors->get_down_left().is_colliding() ? 
                  this->_sensors->get_down_left().get_collision_point() : this->_sensors->get_down_right().get_collision_point();
            }

            this->_data->ground_angle = AirPhysic::get_tile_slope(global,this->_parent->get_node<TileMap>(this->_data->tileset));

            if((this->_data->ground_angle <= 23.0f && this->_data->ground_angle >= 0.0f) || (this->_data->ground_angle <= 360.0f && this->_data->ground_angle >= 339.0f)) {
                this->_data->ground_speed = this->_data->speed.x;
            }
            else if((this->_data->ground_angle <= 45.0f && this->_data->ground_angle > 23.0f) || (this->_data->ground_angle < 339.0f && this->_data->ground_angle >= 316)) {
                this->_data->ground_speed = this->_data->speed.y * 0.5f * -Math::sign(sin(Math::deg_to_rad(this->_data->ground_angle)));
            }
            else {
                this->_data->ground_speed = this->_data->speed.y * -Math::sign(sin(Math::deg_to_rad(this->_data->ground_angle)));
            }    
            
            this->_data->jumping = false;
            this->_data->grounded = true;

            this->_data->speed.y = 0.0f;
        }
    }

    float AirPhysic::get_tile_slope(const Vector2 & position,TileMap * tilemap) {
        if(tilemap != nullptr) {
            TileData * data = tilemap->get_cell_tile_data(0,tilemap->local_to_map(position));
            if(data != nullptr) {
                return std::abs(data->get_custom_data("Slope").operator float());
            }
        }
        return 0.0f;
    }
}