#pragma once

#include "AvlNode.hpp"
#include "Post.hpp"
#include <vector>

/**
 * @class AvlTree
 * @brief Self-balancing binary search tree for storing posts
 * 
 * Implements AVL tree operations: insert, search, traversal, and balancing.
 * Posts are ordered by timestamp (newer posts have larger timestamps).
 */
class AvlTree {
public:
    /**
     * @brief Construct an empty AVL tree
     */
    AvlTree();
    
    /**
     * @brief Destructor - frees all nodes
     */
    ~AvlTree();
    
    /**
     * @brief Insert a post into the tree
     * @param post The post to insert
     */
    void insert(const Post& post);
    
    /**
     * @brief Get N most recent posts in reverse chronological order
     * @param n Number of posts to retrieve (-1 for all)
     * @return Vector of posts sorted by timestamp (newest first)
     */
    std::vector<Post> getRecentPosts(int n) const;
    
    /**
     * @brief Get total number of posts in tree
     * @return Number of posts
     */
    int getSize() const;
    
    /**
     * @brief Check if tree is empty
     * @return true if empty, false otherwise
     */
    bool isEmpty() const;
    
private:
    AvlNode* m_root;
    int m_size;
    
    // Helper functions
    AvlNode* insertHelper(AvlNode* node, const Post& post);
    void destroyTree(AvlNode* node);
    
    // AVL balancing operations
    int getHeight(AvlNode* node) const;
    int getBalanceFactor(AvlNode* node) const;
    void updateHeight(AvlNode* node);
    AvlNode* rotateLeft(AvlNode* node);
    AvlNode* rotateRight(AvlNode* node);
    AvlNode* balance(AvlNode* node);
    
    // Traversal helper (reverse inorder for newest first)
    void reverseInorder(AvlNode* node, std::vector<Post>& posts, int& count, int limit) const;
};