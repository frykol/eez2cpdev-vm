#include "CRep.h"
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
#include "FileReplacer.h"

static std::vector<std::string> split(const std::string& line, const std::string& delimeter){
    std::vector<std::string> tokens;
    size_t start = 0;
    size_t end = line.find(delimeter);

    while (end != std::string::npos) {
        tokens.push_back(line.substr(start, end - start));
        start = end + delimeter.length();
        end = line.find(delimeter, start);
    }
    tokens.push_back(line.substr(start));
    return tokens;
}

static inline void invalid_crep_file_error(int line, const std::string& msg){
    std::cout << "Invalid crep file(" << line << "): " << msg << std::endl;
}

CRep::CRep(const std::filesystem::path& crep_filepath) : m_file(crep_filepath){}

bool CRep::read(){
    std::ifstream read_file(m_file, std::ios::in);

    if(!read_file.is_open()){
        std::cerr << "Couldn't open crep file: " << m_file << std::endl;
        return false;
    }   

    std::string line;
    std::string crep_type("");
    std::string last_token("");

    std::string file_to_modify("");

    std::string to_find("");
    std::string to_replace("");
    std::string *modification_part = &to_find;
    bool found_separator = false;

    int line_couter = 1;
    int change_index = 0;

    const char* types[2] = {"LINE", "CHUNK"};

    while(std::getline(read_file, line)){
        if(line.find_first_not_of(" \t\r\n") == std::string::npos){
            line_couter++;
            continue;
        }

        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }

        std::vector<std::string> tokens = split(line, " ");

        //development only
        // std::cout << "tokens(" << tokens.size() << ")" << ": " << std::endl;
        // for(const std::string& token : tokens){
        //     std::cout << token << " ";
        // }
        // std::cout<<std::endl;
        //-----------
        last_token = tokens[0];

        if((tokens[0] != "FILE") && (file_to_modify.empty())){
            invalid_crep_file_error(line_couter, "No File specified");
            return false;
        }

        if(tokens[0] == "FILE" && file_to_modify.empty() && tokens.size() == 2){
            file_to_modify = tokens[1];
            m_change_indexes.push_back(change_index);

            line_couter++;
            continue;
        }
        else if(tokens[0] == "FILE" && !file_to_modify.empty() && tokens.size() == 2){
            invalid_crep_file_error(line_couter, "File already specified; No end syntax");
            return false;
        }
        else if(tokens[0] == "FILE" && tokens.size() != 2){
            invalid_crep_file_error(line_couter, "Wrong syntax");
            return false;
        }

        if(tokens[0] == "#END" && !file_to_modify.empty() && tokens.size() == 1){
            file_to_modify = "";
            line_couter++;
            continue;
        }
        
        for(int i = 0; i < 2; i++){
            if(tokens[0] == types[i]){
                crep_type = types[i];
                break;
            }
        }

        if(crep_type.empty()){
            invalid_crep_file_error(line_couter, "Invalid crep type");
            return false;
        } 
        else if(tokens.size() < 2){
            invalid_crep_file_error(line_couter, "Wrong syntax");
            return false;
        }

        for(int i = 1; i < tokens.size(); i++){
            if(tokens[i].find("$SEP$") != std::string::npos && found_separator == false){

                std::vector<std::string> to_find_and_change = split(tokens[i], "$SEP$");
                if(to_find_and_change.size() != 2){
                    std::cout << tokens[i] << " " << to_find_and_change.size() << std::endl;
                    invalid_crep_file_error(line_couter, "Wrong syntax");
                    return false;
                }
                if(to_find_and_change[0] == "" || to_find_and_change[1] == ""){
                    invalid_crep_file_error(line_couter, "Wrong syntax");
                    return false;
                }
                modification_part->append(" " + to_find_and_change[0]);
                modification_part = &to_replace;
                modification_part->append(" " + to_find_and_change[1]);
                found_separator = true;
                continue;
            }
            else if(tokens[i].find("$SEP$") != std::string::npos && found_separator == true){
                invalid_crep_file_error(line_couter, "Wrong syntax. More than one separator");
                return false;
            }

            modification_part->append(" " + tokens[i]);
        }
        if(to_find.empty() || to_replace.empty()){
            invalid_crep_file_error(line_couter, "Wrong syntax");
            return false;
        }

        to_find.erase(0, 1);
        to_replace.erase(0, 1);

        //std::cout << to_find << " -> " << to_replace << std::endl;

        LinesToReplace line_to_replace = {};
        line_to_replace.to_replace = to_replace;
        line_to_replace.to_find = to_find;
        line_to_replace.found = true;

        if(crep_type == "LINE"){
            line_to_replace.type = LineToReplaceType::Line;
        }
        else if(crep_type == "CHUNK"){
            line_to_replace.type = LineToReplaceType::Chunk;
        }

        line_to_replace.file_to_modify_path = file_to_modify;

        m_lines_to_replace.push_back(line_to_replace);

        to_find = "";
        to_replace = "";
        modification_part = &to_find;
        crep_type = "";
        found_separator = false;

        change_index++;

        line_couter++;
    }

    if(read_file.eof() && last_token != "#END"){
        invalid_crep_file_error(line_couter, "No end statement");
        return false;
    }   

    // for(const int& index : m_change_indexes){
    //     std::cout << index << std::endl;
    // }

    return true;
}

std::tuple<std::vector<LinesToReplace>, std::deque<int>> CRep::get_lines_to_replace() const{

    return std::make_tuple(m_lines_to_replace, m_change_indexes);
}

void CRep::change_crep_path(const std::filesystem::path& crep_filepath){
    m_file = crep_filepath;
}