//This is a single header library
//define OBJ_PARSER_IMPLEMENTATION to include the function implementation (should be included at least once to compile correctly in a project)
#ifndef OBJ_PARSER_IMPLEMENTATION
#pragma once
#endif

#include <vector>
#include <string>
#include <cstdint>

void obj_parse(const std::string& file_path, std::vector<float>* const vertices, std::vector<std::uint32_t>* const indices);

#ifdef OBJ_PARSER_IMPLEMENTATION

#include <cstddef>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <array>

void obj_parse(const std::string& file_path, std::vector<float>* const vertices, std::vector<std::uint32_t>* const indices)
{
    if (!std::filesystem::exists(file_path))
    {
        std::cerr << "Blender OBJ parser error: " << "File " << file_path << " doesn't exist" << std::endl;
        return;
    }
    if (std::filesystem::is_directory(file_path))
    {
        std::cerr << "Blender OBJ parser error: " << file_path << " is a directory" << std::endl;
        return;
    }

    std::ifstream file(file_path);
    if (!file.is_open())
    {
        std::cerr << "Blender OBJ parser error: " << "Can't open file " << file_path << std::endl;
        return; 
    }
    std::string line = "";
    while(std::getline(file, line)){
        const char first_chr = line[0];
        if (first_chr != '#' && first_chr != 'o')
        {
            if (first_chr == 'v')
            {
                std::size_t line_index = 2;
                for (std::size_t i = 0; i < 3; ++i)
                {
                    std::string num_buff = "";
                    num_buff.reserve(line[line_index] == '-' ? 9 : 8);
                    while (line_index < line.size() && line[line_index] != ' ')
                    {
                        num_buff += line[line_index++];
                    }
                    vertices->push_back(std::stof(num_buff));
                    ++line_index;
                }
            }
            else if (first_chr == 'f')
            {
                std::size_t line_index = 2;
                for (std::size_t i = 0; i < 3; ++i)
                {
                    std::string num_buff = "";
                    while (line_index < line.size() && std::isdigit(line[line_index]))
                    {
                        num_buff += line[line_index++];
                    }
                    indices->push_back(static_cast<std::uint32_t>(std::stoul(num_buff)) - 1);
                    ++line_index;
                }
            }
        }
    }
}
#endif