#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <deque>

struct LinesToReplace;

class CRep{
    public:
        CRep(const std::filesystem::path& crep_filepath);
        bool read();
        std::tuple<std::vector<LinesToReplace>, std::deque<int>> get_lines_to_replace() const;
        void change_crep_path(const std::filesystem::path& crep_filepath);
    private:
        std::filesystem::path m_file;
        std::vector<LinesToReplace> m_lines_to_replace;
        std::deque<int> m_change_indexes;
};