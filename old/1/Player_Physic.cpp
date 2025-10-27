#include "Player_Physic.hpp"

#include "../../../godot-cpp/include/godot_cpp/core/class_db.hpp" 
#include "../../../godot-cpp/gen/include/godot_cpp/classes/input.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/canvas_item.hpp"
#include "../../../godot-cpp/gen/include/godot_cpp/classes/animated_sprite2d.hpp"
#include "../../Utility/Math.hpp"

#include "../../../godot-cpp/gen/include/godot_cpp/variant/utility_functions.hpp"

namespace godot {
    Player_Physic::Player_Physic()
    : _speed(0.0f,1.0f),_ground_speed(0.0f),_ground_angle(0.0f),_grounded(true),_jumping(false),_active(false),_mode(FLOOR),_sensors() {
        this->add_child(&this->_sensors);
    }

    Player_Physic::~Player_Physic() {
        this->remove_child(&this->_sensors);
    }

    void Player_Physic::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_size"),&Player_Physic::get_size);
        ClassDB::bind_method(D_METHOD("set_size"),&Player_Physic::set_size);

        ClassDB::bind_method(D_METHOD("get_tileset"),&Player_Physic::get_tileset);
        ClassDB::bind_method(D_METHOD("set_tileset"),&Player_Physic::set_tileset);

        ClassDB::add_property("Player_Physic",PropertyInfo(Variant::VECTOR2,"Size"),"set_size","get_size");
        ClassDB::add_property("Player_Physic",PropertyInfo(Variant::NODE_PATH,"Tilemap"),"set_tileset","get_tileset");
    }

    Vector2 Player_Physic::get_size() const {
        return Vector2(this->_sensors.get_width(),this->_sensors.get_height());
    }

    Vector2 Player_Physic::get_speed() const {
        return this->_speed;
    }

    float Player_Physic::get_ground_speed() const {
        return this->_ground_speed;
    }

    float Player_Physic::get_ground_angle() const {
        return this->_ground_angle;
    }

    unsigned int Player_Physic::get_mode() const {
        return this->_mode;
    }

    NodePath Player_Physic::get_tileset() const {
        return this->_tileset;
    }

    void Player_Physic::set_size(const Vector2 & size) {
        this->_sensors.set_width(size.x);
        this->_sensors.set_height(size.y);
    }

    void Player_Physic::set_speed(const Vector2 & speed) {
        this->_speed = speed;
    }

    void Player_Physic::set_ground_speed(float ground_speed) {
        this->_ground_speed = ground_speed;
    }

    void Player_Physic::set_mode(const Mode & mode) {
        this->_mode = mode;
    }

    void Player_Physic::set_tileset(const NodePath & node_path) {
        this->_tileset = node_path;
    }

    void Player_Physic::update_position() {
        this->set_position(this->get_position() + this->_speed);
    }

    void Player_Physic::check_wall_sensor() {
        if(static_cast<int>(this->_ground_angle)%90 <= 15) {
            if(this->_sensors.is_right_colliding() && this->_ground_speed >= 0.0f) {
                this->_ground_speed = 0.0f;

                switch (this->_mode) {
                    case FLOOR:
                        this->set_position(Vector2(this->_sensors.get_mid_right().get_collision_point().x-9.0f,this->get_position().y));
                        break;
                    
                    case CEILLING:
                        this->set_position(Vector2(this->_sensors.get_mid_right().get_collision_point().x+9.0f,this->get_position().y));
                        break;

                    case RIGHT:
                        this->set_position(Vector2(this->get_position().x,this->_sensors.get_mid_right().get_collision_point().y+9.0f));
                        break; 
                        
                    case LEFT:
                        this->set_position(Vector2(this->get_position().x,this->_sensors.get_mid_right().get_collision_point().y-9.0f));
                        break; 
                }
            }

            if(this->_sensors.is_left_colliding() && this->_ground_speed <= 0.0f) {
                this->_ground_speed = 0.0f;
                
                switch (this->_mode) {
                    case FLOOR:
                        this->set_position(Vector2(this->_sensors.get_mid_left().get_collision_point().x+9.0f,this->get_position().y));
                        break;
                    
                    case CEILLING:
                        this->set_position(Vector2(this->_sensors.get_mid_left().get_collision_point().x-9.0f,this->get_position().y));
                        break;

                    case RIGHT:
                        this->set_position(Vector2(this->get_position().x,this->_sensors.get_mid_left().get_collision_point().y-9.0f));
                        break; 
                        
                    case LEFT:
                        this->set_position(Vector2(this->get_position().x,this->_sensors.get_mid_left().get_collision_point().y+9.0f));
                        break; 
                }
            }
        }
    }

    void Player_Physic::check_ground_sensor() {
        if(this->_sensors.is_mid_colliding() && static_cast<int>(this->_ground_angle)%90 <= 15 && this->_grounded && !this->_jumping) {
            return;
        }

        if(this->_sensors.is_down_colliding()) {
            this->_grounded = true;
            this->_speed.y = 0.0f;

            this->_sensors.set_down_y_offset(this->_sensors.get_height());

            if(this->_sensors.get_down_left().is_colliding() && this->_sensors.get_down_right().is_colliding()) {
                Vector2 pl = this->_sensors.get_down_left().get_collision_point();
                Vector2 pr = this->_sensors.get_down_right().get_collision_point();

                Vector2 * pc = nullptr;
                switch (this->_mode) {
                    case FLOOR:
                        pc = (pr.y < pl.y ? &pr : &pl);
                        break;

                    case RIGHT:
                        pc = (pr.x < pl.x ? &pr : &pl);
                        break;

                    case CEILLING:
                        pc = (pr.y >= pl.y ? &pr : &pl);
                        break;

                    case LEFT:
                        pc = (pr.x >= pl.x ? &pr : &pl);
                        break;
                }

                this->set_ground_angle(this->get_tile_slope(*pc));       

                switch (this->_mode) {
                    case FLOOR:
                        this->set_position(Vector2(this->get_position().x,pc->y-this->_sensors.get_height()));
                        break;

                    case CEILLING:
                        this->set_position(Vector2(this->get_position().x,pc->y+this->_sensors.get_height()));
                        break;

                    case RIGHT:
                        this->set_position(Vector2(pc->x-this->_sensors.get_height(),this->get_position().y));
                        break;

                    case LEFT:
                        this->set_position(Vector2(pc->x+this->_sensors.get_height(),this->get_position().y));
                        break;
                }
            }
            else {
                Vector2 cp = this->_sensors.get_down_left().is_colliding() ? this->_sensors.get_down_left().get_collision_point() : this->_sensors.get_down_right().get_collision_point();
                this->set_ground_angle(this->get_tile_slope(cp));

                switch (this->_mode) {
                    case FLOOR:
                        this->set_position(Vector2(this->get_position().x,cp.y-this->_sensors.get_height()));
                    break;

                    case CEILLING:
                        this->set_position(Vector2(this->get_position().x,cp.y+this->_sensors.get_height()));
                    break;

                    case RIGHT:
                        this->set_position(Vector2(cp.x-this->_sensors.get_height(),this->get_position().y));
                    break;

                    case LEFT:
                        this->set_position(Vector2(cp.x+this->_sensors.get_height(),this->get_position().y));
                    break;
                }
            }
        }
        else { 
            this->_grounded = false;
        }
    }

    void Player_Physic::manage_sensors() {
        if((this->_ground_speed >= 0.0f && this->_grounded) || (this->_speed.x >= 0.0f && !this->_grounded)) {
            this->_sensors.get_mid_left().set_enabled(false);
            this->_sensors.get_mid_right().set_enabled(true);
        }
        else {
            this->_sensors.get_mid_left().set_enabled(true);
            this->_sensors.get_mid_right().set_enabled(false);
        }

        if(this->_jumping) {
            this->_sensors.set_down_enabled(false);
            this->_sensors.set_up_enabled(true);
        }
        else {
            this->_sensors.set_down_enabled(true);
            this->_sensors.set_up_enabled(false);
        }
    }

    void Player_Physic::grounded_update_ground_speed() {
        this->_ground_speed -= Player_Physic::SLOPE_FACTOR_NORMAL * sin(godot::to_radian(this->_ground_angle));
        this->_speed.x = this->_ground_speed *  cos(godot::to_radian(this->_ground_angle));
        this->_speed.y = this->_ground_speed * -sin(godot::to_radian(this->_ground_angle));
    }

    void Player_Physic::grounded_check_jumping() {
        const Input * input = Input::get_singleton();
        if(input->is_action_pressed("ui_select") && !this->_jumping) {
            this->_jumping = true;
            this->_speed -= Vector2(Player_Physic::JUMP_FORCE * sin(to_radian(this->_ground_angle)),Player_Physic::JUMP_FORCE * cos(to_radian(this->_ground_angle)));
            this->_ground_angle = 0.0f;
            this->_mode = Mode::FLOOR;
            this->set_rotation_degrees(Player_Physic::Mode_To_Angle(this->_mode));
            this->_sensors.set_down_y_offset(0.0f);
        }
    }

    void Player_Physic::grounded_check_inputs() {
        const Input * input = Input::get_singleton();
      
        if(input->is_action_pressed("ui_left")) {
            if(this->_ground_speed > 0) {
                this->_ground_speed -= Player_Physic::DECELERATION_SPEED;
                if(this->_ground_speed <= 0.0f) {
                    this->_ground_speed = -0.5f;
                }
            }
            else if(this->_ground_speed > -Player_Physic::TOP_SPEED) {
                this->_ground_speed -= Player_Physic::ACCELERATION_SPEED;
                if(this->_ground_speed <= -Player_Physic::TOP_SPEED) {
                    this->_ground_speed = -Player_Physic::TOP_SPEED;
                }
            }
        }

        if(input->is_action_pressed("ui_right")) {
            this->_active = true; //!
            if(this->_ground_speed < 0) {
                this->_ground_speed += Player_Physic::DECELERATION_SPEED;
                if(this->_ground_speed >= 0) {
                    this->_ground_speed = 0.5f;
                }
            }
            else if(this->_ground_speed < Player_Physic::TOP_SPEED) {
                this->_ground_speed += Player_Physic::ACCELERATION_SPEED;
                if(this->_ground_speed >= Player_Physic::TOP_SPEED) {
                    this->_ground_speed = Player_Physic::TOP_SPEED;
                }
            }
        }

        if(!input->is_action_pressed("ui_left") && !input->is_action_pressed("ui_right")) {
            this->_ground_speed -= std::min(std::abs(this->_ground_speed),(float)Player_Physic::FRICTION_SPEED) * sign<float>(this->_ground_speed);
        }
    }

    void Player_Physic::air_check_jumping() {
        const Input * input = Input::get_singleton();
        if(!input->is_action_pressed("ui_select")) {
            if(this->_speed.y < -4.0f) {
                this->_speed.y = -4.0f;
            }
            this->_jumping = false;
        }
    }

    void Player_Physic::air_check_inputs() {
        const Input * input = Input::get_singleton();
        if(input->is_action_pressed("ui_left")) {
            this->_speed.x -= Player_Physic::AIR_ACCELERATION_SPEED;
            if(this->_speed.x < -Player_Physic::TOP_SPEED) {
                this->_speed.x = -Player_Physic::TOP_SPEED;
            }
        }

        if(input->is_action_pressed("ui_right")) {
            this->_speed.x += Player_Physic::AIR_ACCELERATION_SPEED;
            if(this->_speed.x > Player_Physic::TOP_SPEED) {
                this->_speed.x = Player_Physic::TOP_SPEED;
            }
        }
    }

    void Player_Physic::air_apply_air_drag() {
        if(this->_speed.y < 0 && this->_speed.y > -4) {
            this->_speed.x -= ((this->_speed.x/0.125)/256);
        }  
    }

    void Player_Physic::air_apply_gravity() {
        if(this->_mode == Mode::FLOOR) {
            this->_speed.y += Player_Physic::GRAVITY_FORCE;
        }
    }

    float Player_Physic::get_tile_slope(const Vector2 & collision_point) {
        TileMap * tilemap = this->get_node<TileMap>(this->_tileset);
        if(tilemap != nullptr) {
            TileData * data = tilemap->get_cell_tile_data(0,tilemap->local_to_map(collision_point));
            if(data != nullptr) {
                return std::abs(data->get_custom_data("Slope").operator float());
            }
        }
        return 0.0f;
    }

    void Player_Physic::set_ground_angle(float ground_angle) {
       
        if(this->_ground_angle >= 46 && this->_ground_angle <= 134) {
            this->_mode = Mode::RIGHT;
        }
        else if(this->_ground_angle >= 135 && this->_ground_angle <= 225) {
            this->_mode = Mode::CEILLING;
        }
        else if(this->_ground_angle >= 226 && this->_ground_angle <= 314) {
            this->_mode = Mode::LEFT;
        }
        else if(((this->_ground_angle >= 315 && this->_ground_angle <= 360) || (this->_ground_angle <= 45 && this->_ground_angle >= 0))) {
            this->_mode = Mode::FLOOR;         
        }

        this->set_rotation_degrees(Player_Physic::Mode_To_Angle(this->_mode));

        //* Can Probably Be Usefull When Define Player_Sprite
        //*this->get_node<AnimatedSprite2D>("AnimatedSprite2D")->set_rotation_degrees(this->_mode - this->_ground_angle);

        this->_ground_angle = ground_angle;
        if(this->_ground_angle == 0.0f) {
            this->_ground_angle = (float)this->_mode;
        } 
    }

    void Player_Physic::_physics_process(double delta) {
        if(this->_active) {
            if(this->_grounded) {
                this->grounded_update_ground_speed(); //? 3.
                this->grounded_check_jumping(); //? 4.
                this->grounded_check_inputs(); //? 5.
                this->manage_sensors();
                this->check_wall_sensor(); //? 7.
                this->update_position(); //? 11.
                this->check_ground_sensor(); //? 13.
            }
            else {
                this->air_check_jumping(); //? 1.
                this->air_check_inputs(); //? 3.
                this->air_apply_air_drag(); //? 4.
                this->update_position(); //? 5.
                
                this->air_apply_gravity(); //? 7.

                //this->set_ground_angle(0.0f); //? 10.
                this->_ground_angle = 0.0f;
                this->_mode = Mode::FLOOR;

                this->manage_sensors();
                this->check_wall_sensor(); //? 11.
                this->check_ground_sensor(); //? 11.
            }
        }
        else {
            this->grounded_check_inputs();
        }
    } 

    float Player_Physic::Mode_To_Angle(Mode mode) {
        switch (mode) {
            case FLOOR:
                return -0.0f;

            case RIGHT:
                return -90.0f;

            case CEILLING:
                return -180.0f;

            case LEFT:
                return -270.0f;
        }
        return -0.0f;
    }
}