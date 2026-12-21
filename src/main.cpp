#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

struct lines_to_find{
    std::string to_find;
    std::string to_replace;
    bool        found;
};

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

    std::ifstream screen_h(internal / "screens.h", std::ios::in);
    if(!screen_h.is_open()){
        std::cerr << "Couldn't open file: " << internal / "screens.h" << std::endl;
    }

    lines_to_find lines_find[3] = {};
    lines_find[0].to_find = "void create_screen_main();";
    lines_find[0].to_replace = "void create_screen_main(lv_obj_t *context);";

    lines_find[1].to_find = "void create_screens();";
    lines_find[1].to_replace = "void create_screens(lv_obj_t *context);";

    lines_find[2].to_find = "#include <lvgl/lvgl.h>";
    lines_find[2].to_replace = "#include \"lvgl.h\"";

    std::vector<std::string> lines;
    std::string line;

    while(std::getline(screen_h, line)){
        for(int i = 0; i < sizeof(lines_find) / sizeof(lines_to_find); i++){
            if(line.find(lines_find[i].to_find) != std::string::npos){
                line = lines_find[i].to_replace;
                lines_find[i].found = true;
            }
        }
        lines.push_back(line);
    }
    screen_h.close();

    std::ofstream screen_h_in(internal / "screens.h");
    if(!screen_h_in.is_open()){
        std::cerr << "Couldn't open: " << internal / "screens.h" << " for write" << std::endl;
        return 1;
    }

    std::cout << "Changing: " << internal / "screens.h" << std::endl;

    for(int i = 0; i < sizeof(lines_find) / sizeof(lines_to_find); i++){
        if(lines_find[i].found){
            std::cout << "Found: " << lines_find[i].to_find << " | Replacing with: " << lines_find[i].to_replace << std::endl;
        }
        else{
            std::cerr << "Couldn't find: " << lines_find[i].to_find << std::endl;
            std::cerr << "File is not vaild. Try again after ensuring eez studio files are correct" << std::endl;
        }
    }

    for(const auto& l : lines){
        screen_h_in << l << '\n';
    }

    screen_h_in.close();

    // for(const auto& entry : std::filesystem::directory_iterator(internal)){
    //     if(entry.is_directory()){
    //         std::cout << "[DIR] " << entry.path().filename().string() << std::endl;
    //     } else{
    //         std::cout << "[FILE] " << entry.path().filename().string() << std::endl;
    //     }
    // }

    return 0;
}