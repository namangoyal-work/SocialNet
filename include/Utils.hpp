#pragma once

#include <string>

/**
 * @brief Utility functions for string manipulation and other helpers
 */
namespace Utils {
    /**
     * @brief Convert string to lowercase
     * @param str Input string
     * @return Lowercase version of input
     */
    std::string toLowerCase(const std::string& str);
    
    /**
     * @brief Get current timestamp in milliseconds
     * @return Current Unix timestamp
     */
    long long getCurrentTimestamp();
    
    /**
     * @brief Trim whitespace from both ends of string
     * @param str Input string
     * @return Trimmed string
     */
    std::string trim(const std::string& str);
}