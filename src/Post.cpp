#include "Post.hpp"

Post::Post(const std::string& content, long long timestamp)
    : m_content(content), m_timestamp(timestamp) {}

std::string Post::getContent() const {
    return m_content;
}

long long Post::getTimestamp() const {
    return m_timestamp;
}

bool Post::operator<(const Post& other) const {
    return m_timestamp < other.m_timestamp;
}

bool Post::operator>(const Post& other) const {
    return m_timestamp > other.m_timestamp;
}

bool Post::operator==(const Post& other) const {
    return m_timestamp == other.m_timestamp;
}