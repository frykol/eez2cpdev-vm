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


//TODO: Implement parsing
void parse_arguments(int argc, char** argv){
    Program_mode pm = Program_mode::None;
    for(int i = 0; i < argc; i++){
        if(i == 1){
            if(!std::strcmp(argv[i], "prepare")){
                pm = Program_mode::Prepare;
            }
            else if(!std::strcmp(argv[i], "deploy")){
                pm = Program_mode::Deploy;
            }
            else{
                break;
            }
        }

    }
}

int main(int argc, char** argv){
    parse_arguments(argc, argv);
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

    if(!std::filesystem::exists(eez_studio_dir) || !std::filesystem::is_directory(eez_studio_dir))
        return 1;


    std::filesystem::remove_all(internal);
    std::filesystem::create_directories(internal);
    
    const auto copyOptions = std::filesystem::copy_options::recursive;
    std::filesystem::copy(eez_studio_dir, internal, copyOptions);

    if(!std::filesystem::exists(internal / "screens.c") || !std::filesystem::exists(internal / "screens.h"))
    {
        std::cerr << "Screens couldn't be found" << std::endl;
        return 1;
    }

    // FileReplacer file_replacer(internal / "screens.h");
    // file_replacer.add_line_to_change("void create_screen_main();", "void create_screen_main(lv_obj_t *context);");
    // file_replacer.add_line_to_change("void create_screens();", "void create_screens(lv_obj_t *context);");
    // file_replacer.add_line_to_change("#include <lvgl/lvgl.h>", "#include \"lvgl.h\"");
    // file_replacer.change();
    // file_replacer.change_source_file(internal / "screens.c");
    // file_replacer.add_chunk_to_change("lv_disp_t", "//Removed by Automation Program");
    // file_replacer.change();

    FileReplacer file_replacer;
    file_replacer.replace_from_crep("lines_to_change.crep");
    file_replacer.change_crep();

    return 0;
}