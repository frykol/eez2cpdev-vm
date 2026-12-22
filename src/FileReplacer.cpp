#include "FileReplacer.h"
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>

FileReplacer::FileReplacer(const std::filesystem::path& filepath) : m_file(filepath), m_crep("") {}
FileReplacer::FileReplacer() : m_file(""), m_crep("") {}

void FileReplacer::change_source_file(const std::string& filepath){
    m_file = filepath;
    m_lines_to_replace.clear();
}

void FileReplacer::add_line_to_change(const std::string& line_to_find, const std::string& found_line_replace){
    LinesToReplace line_to_replace = {};
    line_to_replace.to_find = line_to_find;
    line_to_replace.to_replace = found_line_replace;
    line_to_replace.type = LineToReplaceType::Line;

    m_lines_to_replace.push_back(line_to_replace);
}

void FileReplacer::add_chunk_to_change(const std::string& chunk_to_find, const std::string& chunk_line_replace){
    LinesToReplace line_to_replace = {};
    line_to_replace.to_find = chunk_to_find;
    line_to_replace.to_replace = chunk_line_replace;
    line_to_replace.type = LineToReplaceType::Chunk;

    m_lines_to_replace.push_back(line_to_replace);
}

bool FileReplacer::change(){

    std::ifstream file_read(m_file, std::ios::in);
    if(!file_read.is_open()){
        std::cerr << "Couldn't open file: " << m_file << std::endl;
        return false;
    }

    std::vector<std::string> lines;
    std::string line;

    while(std::getline(file_read, line)){
        for(LinesToReplace& line_to_replace : m_lines_to_replace){
            if(line_to_replace.type == LineToReplaceType::Line && line == line_to_replace.to_find){
                line = line_to_replace.to_replace;
                line_to_replace.found = true;
                continue;
            }
            if(line_to_replace.type == LineToReplaceType::Chunk && line.find(line_to_replace.to_find) != std::string::npos){
                line = line_to_replace.to_replace;
                line_to_replace.found = true;
                continue;
            }
        }

        lines.push_back(line);
    }

    file_read.close();

    std::ofstream file_write(m_file);
    if(!file_write.is_open()){
        std::cerr << "Couldn't open: " << m_file << " for write" << std::endl;
        return false;
    }

    std::cout << "Changing: " << m_file << std::endl;

    for(const LinesToReplace& line_to_replace : m_lines_to_replace){
        if(line_to_replace.found){
            std::cout << "Found: " << line_to_replace.to_find << " | Replacing with: " << line_to_replace.to_replace << std::endl;
        }
        else{
            std::cerr << "Couldn't find: " << line_to_replace.to_find << std::endl;
            std::cerr << "File is not vaild. Try again after ensuring eez studio files are correct" << std::endl;
        }
    }

    for(const auto& l : lines){
        file_write << l << '\n';
    }

    file_write.close();
    m_lines_to_replace.clear();

    return true;
}

void FileReplacer::replace_from_crep(const std::string& crep_filepath){
    m_crep.change_crep_path(crep_filepath);
    bool ret = m_crep.read();
    if(!ret){
        std::cerr << "CRep error" << std::endl;
        return;
    }

    m_lines_to_replace = m_crep.get_lines_to_replace();
}

bool FileReplacer::change_crep(){
}