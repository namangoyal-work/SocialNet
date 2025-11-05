#pragma once

#include "AvlTree.hpp"
#include <string>

/**
 * @class User
 * @brief Represents a user in the social network
 * 
 * Each user has a unique username (case-insensitive) and an AVL tree
 * containing all their posts sorted by timestamp.
 */
class User {
public:
    /**
     * @brief Construct a new User
     * @param username The user's username (will be stored in lowercase)
     */
    explicit User(const std::string& username);
    
    /**
     * @brief Destructor
     */
    ~User();
    
    // Getters (const-correct)
    std::string getUsername() const;
    
    /**
     * @brief Add a post for this user
     * @param content Post content
     * @param timestamp Time of post creation
     */
    void addPost(const std::string& content, long long timestamp);
    
    /**
     * @brief Get N most recent posts
     * @param n Number of posts to retrieve (-1 for all)
     * @return Vector of posts in reverse chronological order
     */
    std::vector<Post> getRecentPosts(int n) const;
    
    /**
     * @brief Get total number of posts
     * @return Number of posts
     */
    int getPostCount() const;
    
private:
    std::string m_username;  // Stored in lowercase
    AvlTree* m_posts;        // AVL tree of posts
};