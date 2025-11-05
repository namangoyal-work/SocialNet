
#include "AvlTree.hpp"
#include <algorithm>

AvlTree::AvlTree() : m_root(nullptr), m_size(0) {}

AvlTree::~AvlTree() {
    destroyTree(m_root);
}

void AvlTree::destroyTree(AvlNode* node) {
    if (node == nullptr) {
        return;
    }
    destroyTree(node->getLeft());
    destroyTree(node->getRight());
    delete node;
}

void AvlTree::insert(const Post& post) {
    m_root = insertHelper(m_root, post);
    m_size++;
}

AvlNode* AvlTree::insertHelper(AvlNode* node, const Post& post) {
    // Standard BST insertion
    if (node == nullptr) {
        return new AvlNode(post);
    }
    
    if (post < node->getPost()) {
        node->setLeft(insertHelper(node->getLeft(), post));
    } else {
        node->setRight(insertHelper(node->getRight(), post));
    }
    
    // Update height and balance
    updateHeight(node);
    return balance(node);
}

int AvlTree::getHeight(AvlNode* node) const {
    return node == nullptr ? 0 : node->getHeight();
}

int AvlTree::getBalanceFactor(AvlNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return getHeight(node->getLeft()) - getHeight(node->getRight());
}

void AvlTree::updateHeight(AvlNode* node) {
    if (node != nullptr) {
        int leftHeight = getHeight(node->getLeft());
        int rightHeight = getHeight(node->getRight());
        node->setHeight(1 + std::max(leftHeight, rightHeight));
    }
}

AvlNode* AvlTree::rotateLeft(AvlNode* node) {
    AvlNode* rightChild = node->getRight();
    AvlNode* leftOfRight = rightChild->getLeft();
    
    // Perform rotation
    rightChild->setLeft(node);
    node->setRight(leftOfRight);
    
    // Update heights
    updateHeight(node);
    updateHeight(rightChild);
    
    return rightChild;
}

AvlNode* AvlTree::rotateRight(AvlNode* node) {
    AvlNode* leftChild = node->getLeft();
    AvlNode* rightOfLeft = leftChild->getRight();
    
    // Perform rotation
    leftChild->setRight(node);
    node->setLeft(rightOfLeft);
    
    // Update heights
    updateHeight(node);
    updateHeight(leftChild);
    
    return leftChild;
}

AvlNode* AvlTree::balance(AvlNode* node) {
    int balanceFactor = getBalanceFactor(node);
    
    // Left heavy
    if (balanceFactor > 1) {
        // Left-Right case
        if (getBalanceFactor(node->getLeft()) < 0) {
            node->setLeft(rotateLeft(node->getLeft()));
        }
        // Left-Left case
        return rotateRight(node);
    }
    
    // Right heavy
    if (balanceFactor < -1) {
        // Right-Left case
        if (getBalanceFactor(node->getRight()) > 0) {
            node->setRight(rotateRight(node->getRight()));
        }
        // Right-Right case
        return rotateLeft(node);
    }
    
    return node;
}

std::vector<Post> AvlTree::getRecentPosts(int n) const {
    std::vector<Post> posts;
    if (m_root == nullptr) {
        return posts;
    }
    
    int count = 0;
    int limit = (n == -1) ? m_size : n;
    reverseInorder(m_root, posts, count, limit);
    return posts;
}

void AvlTree::reverseInorder(AvlNode* node, std::vector<Post>& posts, int& count, int limit) const {
    if (node == nullptr || count >= limit) {
        return;
    }
    
    // Visit right subtree first (newer posts)
    reverseInorder(node->getRight(), posts, count, limit);
    
    // Process current node
    if (count < limit) {
        posts.push_back(node->getPost());
        count++;
    }
    
    // Visit left subtree (older posts)
    reverseInorder(node->getLeft(), posts, count, limit);
}

int AvlTree::getSize() const {
    return m_size;
}

bool AvlTree::isEmpty() const {
    return m_size == 0;
}