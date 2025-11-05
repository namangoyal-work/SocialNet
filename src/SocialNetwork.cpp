#include "SocialNetwork.hpp"
#include "Utils.hpp"
#include <iostream>

SocialNetwork::SocialNetwork() : m_graph(new Graph()), m_postCounter(0) {}

SocialNetwork::~SocialNetwork() {
    delete m_graph;
}

void SocialNetwork::addUser(const std::string& username) {
    if (m_graph->addUser(username)) {
        std::cout << "User " << Utils::toLowerCase(username) << " added successfully." << std::endl;
    } else {
        std::cout << "User " << Utils::toLowerCase(username) << " already exists." << std::endl;
    }
}

void SocialNetwork::addFriend(const std::string& username1, const std::string& username2) {
    std::string lower1 = Utils::toLowerCase(username1);
    std::string lower2 = Utils::toLowerCase(username2);
    
    if (!m_graph->userExists(lower1)) {
        std::cout << "User " << lower1 << " does not exist." << std::endl;
        return;
    }
    
    if (!m_graph->userExists(lower2)) {
        std::cout << "User " << lower2 << " does not exist." << std::endl;
        return;
    }
    
    if (lower1 == lower2) {
        std::cout << "Cannot add user as their own friend." << std::endl;
        return;
    }
    
    if (m_graph->addFriendship(lower1, lower2)) {
        std::cout << "Friendship between " << lower1 << " and " << lower2 << " added successfully." << std::endl;
    } else {
        std::cout << "Failed to add friendship, Maybe "<< lower1 <<" and " <<lower2 << " are already friends."<< std::endl;
    }
}

void SocialNetwork::listFriends(const std::string& username) {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (!m_graph->userExists(lowerUsername)) {
        std::cout << "User " << lowerUsername << " does not exist." << std::endl;
        return;
    }
    
    std::vector<std::string> friends = m_graph->getFriends(lowerUsername);
    
    if (friends.empty()) {
        std::cout << lowerUsername << " has no friends." << std::endl;
    } else {
        std::cout << "Friends of " << lowerUsername << ":" << std::endl;
        for (const std::string& friendName : friends) {
            std::cout << friendName << std::endl;
        }
    }
}

void SocialNetwork::suggestFriends(const std::string& username, int n) {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (!m_graph->userExists(lowerUsername)) {
        std::cout << "User " << lowerUsername << " does not exist." << std::endl;
        return;
    }
    
    std::vector<std::string> suggestions = m_graph->suggestFriends(lowerUsername, n);
    
    if (suggestions.empty()) {
        std::cout << "No friend suggestions for " << lowerUsername << "." << std::endl;
    } else {
        std::cout << "Friend suggestions for " << lowerUsername << ":" << std::endl;
        for (const std::string& suggestion : suggestions) {
            std::cout << suggestion << std::endl;
        }
    }
}

void SocialNetwork::degreesOfSeparation(const std::string& username1, const std::string& username2) {
    std::string lower1 = Utils::toLowerCase(username1);
    std::string lower2 = Utils::toLowerCase(username2);
    
    if (!m_graph->userExists(lower1)) {
        std::cout << "User " << lower1 << " does not exist." << std::endl;
        return;
    }
    
    if (!m_graph->userExists(lower2)) {
        std::cout << "User " << lower2 << " does not exist." << std::endl;
        return;
    }
    
    int degrees = m_graph->degreesOfSeparation(lower1, lower2);
    
    if (degrees == -1) {
        std::cout << -1  << std::endl;
    } else {
        std::cout << "Degrees of separation between " << lower1 << " and " << lower2 << ": " << degrees << std::endl;
    }
}

void SocialNetwork::addPost(const std::string& username, const std::string& content) {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (!m_graph->userExists(lowerUsername)) {
        std::cout << "User " << lowerUsername << " does not exist." << std::endl;
        return;
    }
    
    User* user = m_graph->getUser(lowerUsername);
    if (user != nullptr) {
        user->addPost(content, m_postCounter++);
        std::cout << "Post added for " << lowerUsername << "." << std::endl;
    }
}

void SocialNetwork::outputPosts(const std::string& username, int n) {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (!m_graph->userExists(lowerUsername)) {
        std::cout << "User " << lowerUsername << " does not exist." << std::endl;
        return;
    }
    
    User* user = m_graph->getUser(lowerUsername);
    if (user == nullptr) {
        return;
    }
    if (n == 0 ){
        std::cout << "Only non-zero inputs are allowed" << std::endl;
        return ;
    } 
    std::vector<Post> posts = user->getRecentPosts(n);
    
    if (posts.empty()) {
        std::cout << lowerUsername << " has no posts." << std::endl;
    } else {
        std::cout << "Posts by " << lowerUsername << ":" << std::endl;
        for (const Post& post : posts) {
            std::cout << post.getContent() << std::endl;
        }
    }
}