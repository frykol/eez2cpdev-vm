#pragma once

#include <deque>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include "CRep.h"

enum class LineToReplaceType{
    Line, Chunk
};

struct LinesToReplace{
    std::string         to_find;
    std::string         to_replace;
    bool                found;
    LineToReplaceType   type;

    //Only for crep
    std::filesystem::path file_to_modify_path;
};

class FileReplacer{
    public:
        FileReplacer(const std::filesystem::path& filepath);
        FileReplacer();
        void change_source_file(const std::string& filepath);
        void add_line_to_change(const std::string& line_to_find, const std::string& found_line_replace);
        void add_chunk_to_change(const std::string& chunk_to_find, const std::string& chunk_line_replace);
        void replace_from_crep(const std::string& crep_filepath);
        bool change();
        bool change_crep();
    private:
        std::filesystem::path m_file;

        std::vector<LinesToReplace> m_lines_to_replace;
        std::deque<int> m_change_indexes;

        CRep m_crep;

};