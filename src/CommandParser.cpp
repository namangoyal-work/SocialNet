#include "CommandParser.hpp"
#include "Utils.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

CommandParser::CommandParser(SocialNetwork* network) : m_network(network) {}

void CommandParser::run() {
    std::string line;
    
    while (std::getline(std::cin, line)) {
        line = Utils::trim(line);
        if (!line.empty()) {
            parseCommand(line);
        }
    }
}

void CommandParser::parseCommand(const std::string& line) {
    std::istringstream iss(line);
    std::string command;
    iss >> command;
    
    // Convert command to uppercase for comparison
    std::transform(command.begin(), command.end(), command.begin(), 
                   [](unsigned char c) { return std::toupper(c); });
    
    if (command == "ADD_USER") {
        std::string username;
        iss >> username;
        if (!username.empty()) {
            m_network->addUser(username);
        }
    }
    else if (command == "ADD_FRIEND") {
        std::string username1, username2;
        iss >> username1 >> username2;
        if (!username1.empty() && !username2.empty()) {
            m_network->addFriend(username1, username2);
        }
    }
    else if (command == "LIST_FRIENDS") {
        std::string username;
        iss >> username;
        if (!username.empty()) {
            m_network->listFriends(username);
        }
    }
    else if (command == "SUGGEST_FRIENDS") {
        std::string username;
        long long n;
        iss >> username >> n;
        if (!username.empty()) {
            m_network->suggestFriends(username, n);
        }
    }
    else if (command == "DEGREES_OF_SEPARATION") {
        std::string username1, username2;
        iss >> username1 >> username2;
        if (!username1.empty() && !username2.empty()) {
            m_network->degreesOfSeparation(username1, username2);
        }
    }
    else if (command == "ADD_POST") {
        std::string username;
        iss >> username;
        std::string content;
        iss >> content; 
        if (!username.empty()) {
           // std::string content = extractQuotedContent(line);
            if (!content.empty()) {
                m_network->addPost(username, content);
            }
        }
    }
    else if (command == "OUTPUT_POSTS") {
        std::string username;
        long long n;
        iss >> username >> n;
        if (!username.empty()) {
            m_network->outputPosts(username, n);
        }
    }
    else if (command == "EXIT" || command == "QUIT") {
        std::cout << "Exiting..." << std::endl;
        exit(0);
    }
    else {
        std::cout << "Unknown command: " << command << std::endl;
    }
}
// I came to know about this clarification posted on MS Teams later that we are not supposed to put in "post_content" instead it is post_content.
/**
 * std::string CommandParser::extractQuotedContent(const std::string& line) {
    size_t firstQuote = line.find('"');
    size_t lastQuote = line.rfind('"');
    
    if (firstQuote != std::string::npos && lastQuote != std::string::npos && firstQuote < lastQuote) {
        return line.substr(firstQuote + 1, lastQuote - firstQuote - 1);
    }
    
    return "";
}
**/