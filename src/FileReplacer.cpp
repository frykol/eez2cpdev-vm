#include "FileReplacer.h"
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <algorithm>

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

    auto [lines, indexes] = m_crep.get_lines_to_replace();
    m_lines_to_replace = lines;
    m_change_indexes = indexes;
}

bool FileReplacer::change_crep(){
    std::ifstream file_read;
    std::ofstream file_write;

    std::vector<std::string> lines;
    std::string line;

    if(m_change_indexes.size() == 0)
        return false;

    while(!m_change_indexes.empty()){
        int begin_index = m_change_indexes.front();
        m_change_indexes.pop_front();

        int last_index;
        if(m_change_indexes.empty()){
            last_index = m_lines_to_replace.size();
        }
        else{
            last_index = m_change_indexes.front();
        }   

        // std::cout << "Begin: " << begin_index << " End: " << last_index << std::endl;
        // std::cout << "SIZE LINES: " << m_lines_to_replace.size() << " SIZE INDEX: " << m_change_indexes.size() << std::endl; 

        file_read.open(m_lines_to_replace[begin_index].file_to_modify_path);
        if(!file_read.is_open()){
            std::cerr << "Couldn't open file " << m_lines_to_replace[begin_index].file_to_modify_path << std::endl;
            return false;
        }
        while(std::getline(file_read, line)){
            for(int i = begin_index; i < last_index; i++){
                LinesToReplace line_to_replace = m_lines_to_replace[i];
                if(line_to_replace.type == LineToReplaceType::Line && line == line_to_replace.to_find){
                    line = line_to_replace.to_replace;
                    line_to_replace.found = true;
                }
                if(line_to_replace.type == LineToReplaceType::Chunk && line.find(line_to_replace.to_find) != std::string::npos){
                    line = line_to_replace.to_replace;
                    line_to_replace.found = true;
                }
            }   
            lines.push_back(line);
        }

        file_read.close();

        file_write.open(m_lines_to_replace[begin_index].file_to_modify_path);
        if(!file_write.is_open()){
            std::cerr << "Couldn't open file: " << m_lines_to_replace[begin_index].file_to_modify_path << std::endl;
            return false;
        }

        std::cout << "Changing: " << m_lines_to_replace[begin_index].file_to_modify_path << std::endl;

        for(int i = begin_index; i < last_index; i++){
            LinesToReplace &line_to_replace = m_lines_to_replace[i];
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
        lines.clear();

    }

    return true;
}