#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

#include "FileReplacer.h"
#include "CRep.h"

enum class Program_mode{
    None, Prepare, Deploy
};

struct Program_args{
    Program_mode pm;
    std::string path;
};


//TODO: Implement parsing
Program_args parse_arguments(int argc, char** argv){
    Program_args pa = {};
    pa.pm = Program_mode::None;

    if(argc != 3){
        std::cerr << "Wrong usage" << std::endl;
        return pa;
    }

    if(!std::strcmp(argv[1], "prepare")){
        pa.pm = Program_mode::Prepare;
    }
    else if(!std::strcmp(argv[1], "deploy")){
        pa.pm = Program_mode::Deploy;
    }
    else{
        std::cerr << "Wrong mode" << std::endl;
    }

    pa.path = std::string(argv[2]);
    return pa;
}

int main(int argc, char** argv){
    Program_args pa = parse_arguments(argc, argv);

    if(pa.pm == Program_mode::None){
        return 1;
    }

    std::filesystem::path program_dir;

    #ifdef _WIN32
        const char* base_dir = std::getenv("LOCALAPPDATA");
    #else
        const char* base_dir = std::getenv("HOME");
    #endif


    if(!base_dir)
        return 1;
    
    #ifdef _WIN32
        program_dir = std::filesystem::path(base_dir) / "eez2cpdev-vm";
    #else
        program_dir = std::filesystem::path(base_dir) / ".eez2cpdev-vm";
    #endif

    std::filesystem::create_directories(program_dir);

    std::filesystem::path internal = program_dir / "internal";

    

    std::filesystem::path eez_studio_dir = "/home/frykol/eez-projects/testgui/src/ui";

    
    
    if(pa.pm == Program_mode::Prepare){
        if(!std::filesystem::exists(eez_studio_dir) || !std::filesystem::is_directory(eez_studio_dir))
            return 1;

        std::filesystem::remove_all(internal);
        std::filesystem::create_directories(internal);
        
        const auto copyOptions = std::filesystem::copy_options::recursive;
        std::filesystem::copy(eez_studio_dir, internal, copyOptions);

        // if(!std::filesystem::exists(internal / "screens.c") || !std::filesystem::exists(internal / "screens.h"))
        // {
        //     std::cerr << "Screens couldn't be found" << std::endl;
        //     return 1;
        // }

        FileReplacer file_replacer;
        file_replacer.replace_from_crep(pa.path);
        file_replacer.change_crep();

    }
    else if(pa.pm == Program_mode::Deploy){
        std::filesystem::path eez_studio_hmi_path(pa.path);
        if(!std::filesystem::exists(eez_studio_hmi_path) || eez_studio_hmi_path.filename() != "eez_studio" || !std::filesystem::is_directory(eez_studio_hmi_path)){
            std::cerr << "Wrong deploy path" << std::endl;
            return 1;
        }
        std::filesystem::remove_all(pa.path);
        std::filesystem::create_directories(pa.path);

        const auto copyOptions = std::filesystem::copy_options::recursive;
        std::filesystem::copy(internal, pa.path, copyOptions);
    }

    return 0;
}