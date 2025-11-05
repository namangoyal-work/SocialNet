#pragma once

#include "User.hpp"
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>

/**
 * @class Graph
 * @brief Represents the social network graph using adjacency list
 * 
 * Each vertex is a User, and edges represent friendships (bidirectional).
 * Uses unordered_map for O(1) user lookup by username.
 */
class Graph {
public:
    /**
     * @brief Construct an empty graph
     */
    Graph();
    
    /**
     * @brief Destructor - frees all users
     */
    ~Graph();
    
    /**
     * @brief Add a new user to the network
     * @param username Username (case-insensitive)
     * @return true if added successfully, false if already exists
     */
    bool addUser(const std::string& username);
    
    /**
     * @brief Add friendship between two users
     * @param username1 First user
     * @param username2 Second user
     * @return true if added successfully, false if either user doesn't exist
     */
    bool addFriendship(const std::string& username1, const std::string& username2);
    
    /**
     * @brief Get pointer to User object
     * @param username Username to lookup
     * @return Pointer to User, or nullptr if not found
     */
    User* getUser(const std::string& username) const;
    
    /**
     * @brief Check if user exists
     * @param username Username to check
     * @return true if exists, false otherwise
     */
    bool userExists(const std::string& username) const;
    
    /**
     * @brief Get all friends of a user (alphabetically sorted)
     * @param username Username
     * @return Vector of friend usernames
     */
    std::vector<std::string> getFriends(const std::string& username) const;
    
    /**
     * @brief Calculate shortest path between two users (BFS)
     * @param username1 Start user
     * @param username2 End user
     * @return Length of shortest path, or -1 if no path exists
     */
    int degreesOfSeparation(const std::string& username1, const std::string& username2) const;
    
    /**
     * @brief Suggest friends (friends of friends)
     * @param username Username
     * @param n Number of suggestions
     * @return Vector of suggested usernames ranked by mutual friends
     */
    std::vector<std::string> suggestFriends(const std::string& username, int n) const;
    
private:
    // Username (lowercase) -> User object
    std::unordered_map<std::string, User*> m_users;
    
    // Adjacency list: username -> set of friend usernames
    std::unordered_map<std::string, std::unordered_set<std::string>> m_adjacencyList;
};