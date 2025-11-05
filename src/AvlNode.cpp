#include "AvlNode.hpp"

AvlNode::AvlNode(const Post& post)
    : m_post(post), m_height(1), m_left(nullptr), m_right(nullptr) {}

AvlNode::~AvlNode() {
    // Destructor - memory cleanup handled by AvlTree
}

Post AvlNode::getPost() const {
    return m_post;
}

long long AvlNode::getTimestamp() const {
    return m_post.getTimestamp();
}

int AvlNode::getHeight() const {
    return m_height;
}

AvlNode* AvlNode::getLeft() const {
    return m_left;
}

AvlNode* AvlNode::getRight() const {
    return m_right;
}

void AvlNode::setHeight(int height) {
    m_height = height;
}

void AvlNode::setLeft(AvlNode* left) {
    m_left = left;
}

void AvlNode::setRight(AvlNode* right) {
    m_right = right;
}