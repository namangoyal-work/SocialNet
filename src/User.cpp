#include "User.hpp"
#include "Utils.hpp"

User::User(const std::string& username)
    : m_username(Utils::toLowerCase(username)), m_posts(new AvlTree()) {}

User::~User() {
    delete m_posts;
}

std::string User::getUsername() const {
    return m_username;
}

void User::addPost(const std::string& content, long long timestamp) {
    Post post(content, timestamp);
    m_posts->insert(post);
}

std::vector<Post> User::getRecentPosts(int n) const {
    return m_posts->getRecentPosts(n);
}

int User::getPostCount() const {
    return m_posts->getSize();
}