#include "register_types.hpp"

#include "../godot-cpp/gdextension/gdextension_interface.h"

#include "../godot-cpp/include/godot_cpp/core/defs.hpp"
#include "../godot-cpp/include/godot_cpp/core/class_db.hpp" 
#include "../godot-cpp/include/godot_cpp/godot.hpp"

#include "Object/Physic/Sensor/VerticalSensorBox.hpp"
#include "Object/Physic/Sensor/HorizontalSensorBox.hpp"
#include "Object/Physic/Player/PlayerPhysic.hpp"

namespace godot {
    void initialize_physic_module(ModuleInitializationLevel p_level) {
        if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
            return;
        }

        //ClassDB::register_class<Sensor_Box>();
        //ClassDB::register_class<Player_Physic>();

        //ClassDB::register_class<SensorBox>();
        //ClassDB::register_class<PlayerPhysic>();

        ClassDB::register_class<VerticalSensorBox>();
        ClassDB::register_class<HorizontalSensorBox>();
        ClassDB::register_class<PlayerPhysicData>();
        ClassDB::register_class<PlayerPhysic>();
    }

    void uninitialize_physic_module(ModuleInitializationLevel p_level) {
        if(p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
            return;
        }
    }

    extern "C" {
        GDExtensionBool GDE_EXPORT physic_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_adr,const GDExtensionClassLibraryPtr p_lib,GDExtensionInitialization * r_init) {
            GDExtensionBinding::InitObject init_obj(p_get_proc_adr,p_lib,r_init);
            init_obj.register_initializer(initialize_physic_module);
            init_obj.register_terminator(uninitialize_physic_module);
            init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

            return init_obj.init();
        }
    }
}