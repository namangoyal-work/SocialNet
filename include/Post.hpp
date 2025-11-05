#pragma once

#include <string>

/**
 * @class Post
 * @brief Represents a single post created by a user
 * 
 * Stores the post content and timestamp. Posts are ordered by timestamp
 * in the AVL tree.
 */
class Post {
public:
    /**
     * @brief Construct a new Post object
     * @param content The content of the post
     * @param timestamp Unix timestamp of post creation
     */
    Post(const std::string& content, long long timestamp);
    
    // Getters (const-correct)
    std::string getContent() const;
    long long getTimestamp() const;
    
    // Comparison operators for AVL tree ordering
    bool operator<(const Post& other) const;
    bool operator>(const Post& other) const;
    bool operator==(const Post& other) const;
    
private:
    std::string m_content;
    long long m_timestamp;
};