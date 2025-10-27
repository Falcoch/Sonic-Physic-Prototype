#include "PhysicData.hpp"

namespace godot {
    PlayerPhysicData::PlayerPhysicData() 
    : _ground_angle(0.0f),_ground_speed(0.0f),_grounded(false),_can_jump(false),_jumping(false),_speed(),_tileset() {

    }

    void PlayerPhysicData::_bind_methods() {
        ClassDB::bind_method(D_METHOD("get_tileset"),&PlayerPhysicData::get_tileset);
        ClassDB::bind_method(D_METHOD("set_tileset"),&PlayerPhysicData::set_tileset);

        ClassDB::add_property("PlayerPhysicData",PropertyInfo(Variant::NODE_PATH,"Tile Map"),"set_tileset","get_tileset");

        ClassDB::bind_method(D_METHOD("set_ground_speed"),&PlayerPhysicData::set_ground_speed);
        ClassDB::bind_method(D_METHOD("get_ground_speed"),&PlayerPhysicData::get_ground_speed);

        ClassDB::add_property("PlayerPhysicData",PropertyInfo(Variant::FLOAT,"Ground Speed"),"set_ground_speed","get_ground_speed");

        ClassDB::bind_method(D_METHOD("set_ground_anlge"),&PlayerPhysicData::set_ground_angle);
        ClassDB::bind_method(D_METHOD("get_ground_anlge"),&PlayerPhysicData::get_ground_angle);

        ClassDB::add_property("PlayerPhysicData",PropertyInfo(Variant::FLOAT,"Ground Angle"),"set_ground_anlge","get_ground_anlge");

        ClassDB::bind_method(D_METHOD("set_grounded"),&PlayerPhysicData::set_grounded);
        ClassDB::bind_method(D_METHOD("get_grounded"),&PlayerPhysicData::is_grounded);

        ClassDB::add_property("PlayerPhysicData",PropertyInfo(Variant::BOOL,"Grounded"),"set_grounded","get_grounded");
    }

    float PlayerPhysicData::get_ground_angle() const {
        return this->_ground_angle;
    }

    float PlayerPhysicData::get_ground_angle_rad() const {
        return Math::deg_to_rad(this->_ground_angle);
    }

    float PlayerPhysicData::get_ground_speed() const {
        return this->_ground_speed;
    }

    bool PlayerPhysicData::is_grounded() const {
        return this->_grounded;
    }

    bool PlayerPhysicData::is_jumping() const {
        return this->_jumping;
    }

    bool PlayerPhysicData::can_jump() const {
        return this->_can_jump;
    }

    const Vector2 & PlayerPhysicData::get_speed() const {
        return this->_speed;
    }

    const NodePath & PlayerPhysicData::get_tileset() const {
        return this->_tileset;
    }

    PhysicMode PlayerPhysicData::get_mode() const {
        return this->_mode;
    }

    void PlayerPhysicData::set_ground_angle(float angle) {
        this->_ground_angle = angle;
    }

    void PlayerPhysicData::set_mode(PhysicMode mode) {
        this->_mode = mode;
    }

    void PlayerPhysicData::set_ground_speed(float speed) {
        this->_ground_speed = speed;
    }

    void PlayerPhysicData::add_ground_speed(float speed) {
        this->_ground_speed += speed;
    }

    void PlayerPhysicData::set_grounded(bool state) {
        this->_grounded = state;
    }

    void PlayerPhysicData::set_can_jump(bool state) {
        this->_can_jump = state;
    }

    void PlayerPhysicData::set_jumping(bool state) {
        this->_jumping = state;
    }

    void PlayerPhysicData::set_speed(const Vector2 & speed) {
        this->_speed = speed;
    }

    void PlayerPhysicData::set_speed(float x,float y) {
        this->_speed = Vector2(x,y);
    }

    void PlayerPhysicData::set_speed_x(float x) {
        this->_speed.x = x;
    } 

    void PlayerPhysicData::set_speed_y(float y) {
        this->_speed.y = y;
    } 

    void PlayerPhysicData::add_speed(const Vector2 & speed) {
        this->_speed += speed;
    }

    void PlayerPhysicData::add_speed(float x,float y) {
        this->_speed += Vector2(x,y);
    }

    void PlayerPhysicData::add_speed_x(float x) {
        this->_speed.x += x;
    }

    void PlayerPhysicData::add_speed_y(float y) {
        this->_speed.y += y;
    }

    void PlayerPhysicData::set_tileset(const NodePath & path) {
        this->_tileset = path;
    }

    PhysicMode Angle_To_Mode_Ground(float angle) {
        angle = Math::abs(angle);
        if((angle >= 0.0f && angle <= 45.0f) || (angle >= 315.0f && angle <= 360.0f)) {
            return PhysicMode::FLOOR;
        }

        if(angle >= 46.0f && angle <= 134.0f) {
            return PhysicMode::RIGHT;
        }

        if(angle >= 135.0f && angle <= 225.0f) {
            return PhysicMode::CEILLING;
        }

        if(angle >= 226.0f && angle <= 314.0f) {
            return PhysicMode::LEFT;
        }

        return PhysicMode::FLOOR;
    }

    PhysicMode Angle_To_Mode_Wall(float angle) {
        angle = Math::abs(angle);
        if((angle >= 0.0f && angle <= 44.0f) || (angle >= 316.0f && angle <= 360.0f)) {
            return PhysicMode::FLOOR;
        }

        if(angle >= 45.0f && angle <= 135.0f) {
            return PhysicMode::RIGHT;
        }

        if(angle >= 136.0f && angle <= 224.0f) {
            return PhysicMode::CEILLING;
        }

        if(angle >= 225.0f && angle <= 315.0f) {
            return PhysicMode::LEFT;
        }

        return PhysicMode::FLOOR;
    }

    float Mode_To_Angle(PhysicMode mode) {
        switch (mode) {
            case FLOOR:
                return 0.0f;

            case RIGHT:
                return -90.0f;

            case CEILLING:
                return -180.0f;

            case LEFT:
                return -270.0f;
            
            default:
                return 0.0f;
        }
        return 0.0f;
    }

    float get_tilemap_slope(const TileMap * tilemap,const Vector2 & position) {
        if(tilemap != nullptr) {
            TileData * data = tilemap->get_cell_tile_data(0,tilemap->local_to_map(position));
            if(data != nullptr) {
                return std::abs(data->get_custom_data("Slope").operator float());
            }
        }
        return 0.0f;
    }
}