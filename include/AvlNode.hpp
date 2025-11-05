#pragma once

#include "Post.hpp"

/**
 * @class AvlNode
 * @brief Node in an AVL tree storing a Post
 * 
 * Contains left and right child pointers, height for balancing,
 * and the Post data.
 */
class AvlNode {
public:
    /**
     * @brief Construct a new AVL Node
     * @param post The post to store in this node
     */
    explicit AvlNode(const Post& post);
    
    // Destructor
    ~AvlNode();
    
    // Getters (const-correct)
    Post getPost() const;
    long long getTimestamp() const;
    int getHeight() const;
    AvlNode* getLeft() const;
    AvlNode* getRight() const;
    
    // Setters
    void setHeight(int height);
    void setLeft(AvlNode* left);
    void setRight(AvlNode* right);
    
private:
    Post m_post;
    int m_height;
    AvlNode* m_left;
    AvlNode* m_right;
};