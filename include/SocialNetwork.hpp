#pragma once

#include "Graph.hpp"
#include <string>

/**
 * @class SocialNetwork
 * @brief High-level interface for managing the social network
 * 
 * Provides methods that correspond to command-line operations.
 * Uses Graph internally to manage users and friendships.
 */
class SocialNetwork {
public:
    /**
     * @brief Construct a new Social Network
     */
    SocialNetwork();
    
    /**
     * @brief Destructor
     */
    ~SocialNetwork();
    
    /**
     * @brief Add a new user
     * @param username Username (case-insensitive)
     */
    void addUser(const std::string& username);
    
    /**
     * @brief Add friendship between two users
     * @param username1 First user
     * @param username2 Second user
     */
    void addFriend(const std::string& username1, const std::string& username2);
    
    /**
     * @brief List all friends of a user
     * @param username Username
     */
    void listFriends(const std::string& username);
    
    /**
     * @brief Suggest N friends for a user
     * @param username Username
     * @param n Number of suggestions
     */
    void suggestFriends(const std::string& username, int n);
    
    /**
     * @brief Calculate degrees of separation between two users
     * @param username1 First user
     * @param username2 Second user
     */
    void degreesOfSeparation(const std::string& username1, const std::string& username2);
    
    /**
     * @brief Add a post for a user
     * @param username Username
     * @param content Post content
     */
    void addPost(const std::string& username, const std::string& content);
    
    /**
     * @brief Output N most recent posts of a user
     * @param username Username
     * @param n Number of posts (-1 for all)
     */
    void outputPosts(const std::string& username, int n);
    
private:
    Graph* m_graph;
    long long m_postCounter;  // Auto-incrementing timestamp for posts
};