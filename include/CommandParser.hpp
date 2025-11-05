#pragma once

#include "SocialNetwork.hpp"
#include <string>

/**
 * @class CommandParser
 * @brief Parses and executes commands from stdin
 * 
 * Reads command-line input and calls appropriate SocialNetwork methods.
 */
class CommandParser {
public:
    /**
     * @brief Construct a command parser
     * @param network Pointer to SocialNetwork instance
     */
    explicit CommandParser(SocialNetwork* network);
    
    /**
     * @brief Start reading and executing commands from stdin
     * 
     * Continues until EOF or exit command
     */
    void run();
    
private:
    SocialNetwork* m_network;
    
    /**
     * @brief Parse and execute a single command line
     * @param line The command line to parse
     */
    void parseCommand(const std::string& line);
    
    /**
     * @brief Extract content from quotes in ADD_POST command
     * @param line The command line
     * @return The post content between quotes
     */
    std::string extractQuotedContent(const std::string& line);
};