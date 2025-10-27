#include "AirPhysic.hpp"

#include "../../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    AirPhysic::AirPhysic(Node2D * parent,PhysicData & data,HorizontalSensorBox & h_box,VerticalSensorBox & v_box)
    : _parent(parent),_data(&data),_h_sensor(&h_box),_v_sensor(&v_box) {

    }

    AirPhysic::~AirPhysic() {
        
    }

    void AirPhysic::apply(const Input & input) {
        this->check_jumping(input);
        this->check_inputs(input);

        this->apply_air_drag();

        this->update_position();

        this->apply_gravity();

        this->_data->ground_speed = 0.0f;
        this->_data->ground_angle = 0.0f;
        this->_data->mode = PhysicMode::FLOOR;

        this->set_ground_angle(0.0f);

        this->_h_sensor->set_rotation(0.0f);
        this->_v_sensor->set_rotation(0.0f);

        this->manage_sensor();

        this->check_wall_sensor();
        this->check_ground_sensor();
        this->check_top_sensor();
    }

    void AirPhysic::manage_sensor() {
        if(this->_data->jumping) {
            this->_v_sensor->set_down_enabeled(false);
        }
        else {
            this->_v_sensor->set_down_enabeled(true);
        }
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
            this->move_left();
        }

        if(input.is_action_pressed("ui_right")) {
            this->move_right();
        }
    }

    //TODO
    void AirPhysic::check_wall_sensor() {
        this->_h_sensor->set_position(this->_data->speed);
            
        if(this->_h_sensor->is_right_colliding() && this->_data->ground_speed >= 0.0f) {
            this->_data->speed.x = 0.0f;

            Vector2 local = this->_parent->to_local(this->_h_sensor->get_mid_right().get_collision_point());

            if(local.x > this->_h_sensor->get_right_width()) {
                this->_parent->move_local_x(local.x-(this->_h_sensor->get_right_width()));
            }
            else {
                this->_parent->move_local_x(-((this->_h_sensor->get_right_width())-local.x));
            }
        }

        if(this->_h_sensor->is_left_colliding() && this->_data->ground_speed <= 0.0f) {
            this->_data->speed.x = 0.0f;

            Vector2 local = this->_parent->to_local(this->_h_sensor->get_mid_left().get_collision_point());

            if(local.x > this->_h_sensor->get_left_width()) {
                this->_parent->move_local_x(local.x+(this->_h_sensor->get_left_width()));
            }
            else {
                this->_parent->move_local_x(((this->_h_sensor->get_left_width())+local.x));
            }
        }

        this->_h_sensor->set_position(Vector2(0.0f,0.0f));
    }

    //TODO
    void AirPhysic::check_top_sensor() {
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
            
            Vector2 local = this->_parent->to_local(global);
            local.y = Math::abs(local.y);

            if(local.y < this->_v_sensor->get_top_height()) {
                this->_parent->move_local_y(this->_v_sensor->get_down_height()-local.y);
            }
        }
    }

    //TODO
    void AirPhysic::check_ground_sensor() {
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

        if(this->_v_sensor->is_down_colliding()) {
            Vector2 global;

            if(this->_v_sensor->get_down_left().is_colliding() && this->_v_sensor->get_down_right().is_colliding()) {
                global = this->_parent->to_local(this->_v_sensor->get_down_left().get_collision_point()).y <= this->_parent->to_local(this->_v_sensor->get_down_right().get_collision_point()).y ? 
                        this->_v_sensor->get_down_left().get_collision_point() : this->_v_sensor->get_down_right().get_collision_point();  
            }
            else {
                global = this->_v_sensor->get_down_left().is_colliding() ? 
                  this->_v_sensor->get_down_left().get_collision_point() : this->_v_sensor->get_down_right().get_collision_point();
            }

            Vector2 local = this->_parent->to_local(global);

            this->set_angle(get_tilemap_slope(this->_parent->get_node<TileMap>(this->_data->tileset),global));

            if((this->_data->ground_angle <= 23.0f && this->_data->ground_angle >= 0.0f) || (this->_data->ground_angle <= 360.0f && this->_data->ground_angle >= 339.0f)) {
                this->_data->ground_speed = this->_data->speed.x;
            }
            else if((this->_data->ground_angle <= 45.0f && this->_data->ground_angle > 23.0f) || (this->_data->ground_angle < 339.0f && this->_data->ground_angle >= 316)) {
                this->_data->ground_speed = this->_data->speed.y * 0.5f * -Math::sign(Math::deg_to_rad(this->_data->ground_angle));
            }
            else {
                this->_data->ground_speed = this->_data->speed.y * -Math::sign(sin(Math::deg_to_rad(this->_data->ground_angle)));
            }   

            if(local.y > this->_v_sensor->get_down_height()) {
                this->_parent->move_local_y(local.y-this->_v_sensor->get_down_height());
            }

            if(local.y < this->_v_sensor->get_down_height()) {
                this->_parent->move_local_y(-(this->_v_sensor->get_down_height()-local.y));
            } 
            
            this->_data->jumping = false;
            this->_data->grounded = true;

            this->_data->speed.y = 0.0f;
        }
    }

    void AirPhysic::move_left() {
        this->_data->speed.x -= AirPhysic::AIR_ACCELERATION_SPEED;
        if(this->_data->speed.x < -AirPhysic::TOP_SPEED) {
            this->_data->speed.x = -AirPhysic::TOP_SPEED;
        }
    }

    void AirPhysic::move_right() {
        this->_data->speed.x += AirPhysic::AIR_ACCELERATION_SPEED;
        if(this->_data->speed.x > AirPhysic::TOP_SPEED) {
            this->_data->speed.x = AirPhysic::TOP_SPEED;
        }
    }

    void AirPhysic::set_angle(float angle) {
        this->set_ground_angle(angle);
        this->set_wall_angle(angle);
    }

    void AirPhysic::set_ground_angle(float angle) {
        this->_data->mode = Angle_To_Mode_Ground(this->_data->ground_angle);
        this->_parent->set_rotation_degrees(this->_data->mode);
        this->_h_sensor->set_global_rotation_degrees(Angle_To_Mode_Wall(this->_data->ground_angle));

        this->_data->ground_angle = angle;
        if(this->_data->ground_angle == 0.0f) {
            this->_data->ground_angle = (float)-this->_data->mode;
        }
    }

    void AirPhysic::set_wall_angle(float rad) {
       //this->_h_sensor->set_rotation(this->_data->mode);
    }
}