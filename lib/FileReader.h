/**
 * @file FileReader.h
 * @brief Header file for the file reader that defines the function for reading files.
 *
 * @author Jawad
 * @date 2026-05
 */

#pragma once
#include <string>
#include <fstream>
#include <sstream>

class FileReader {
public:
    static std::string read(const std::string& path);
};