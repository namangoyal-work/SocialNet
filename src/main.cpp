#include "CommandParser.hpp"
#include "SocialNetwork.hpp"
#include <iostream>

/**
 * @brief Main entry point for SocialNet Simulator
 * @param None 
 * Creates a SocialNetwork instance and starts the command parser
 * to read and execute commands from stdin and write the output in stdout.
 */
int main() {
    std::cout << "=========================================" << std::endl;
    std::cout << "   SocialNet Simulator - COL106" << std::endl;
    std::cout << "=========================================" << std::endl;
    std::cout << "Enter commands (type EXIT to quit):" << std::endl;
    std::cout << std::endl;
    
    SocialNetwork network;
    CommandParser parser(&network);
    parser.run();
    
    return 0;
}