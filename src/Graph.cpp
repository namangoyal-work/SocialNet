#include "Graph.hpp"
#include "Utils.hpp"
#include <algorithm>
#include <queue>
#include <map>

Graph::Graph() {}

Graph::~Graph() {
    for (auto& pair : m_users) {
        delete pair.second;
    }
}

bool Graph::addUser(const std::string& username) {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (m_users.find(lowerUsername) != m_users.end()) {
        return false;  // User already exists
    }
    
    m_users[lowerUsername] = new User(lowerUsername);
    m_adjacencyList[lowerUsername] = std::unordered_set<std::string>();
    return true;
}

bool Graph::addFriendship(const std::string& username1, const std::string& username2) {
    std::string lower1 = Utils::toLowerCase(username1);
    std::string lower2 = Utils::toLowerCase(username2);
    
    // Check if both users exist
    if (!userExists(lower1) || !userExists(lower2)) {
        return false;
    }
    
    // Don't allow self-friendship
    if (lower1 == lower2) {
        return false;
    }
    // Checking if a friendship already exissts betweent he given usernames
    for(std::string str : m_adjacencyList[lower1] ){
        if (str == lower2){
            return false;
        }
    } 



    // Add bidirectional friendship
    m_adjacencyList[lower1].insert(lower2);
    m_adjacencyList[lower2].insert(lower1);
    return true;
}

User* Graph::getUser(const std::string& username) const {
    std::string lowerUsername = Utils::toLowerCase(username);
    auto it = m_users.find(lowerUsername);
    if (it != m_users.end()) {
        return it->second;
    }
    return nullptr;
}

bool Graph::userExists(const std::string& username) const {
    std::string lowerUsername = Utils::toLowerCase(username);
    return m_users.find(lowerUsername) != m_users.end();
}

std::vector<std::string> Graph::getFriends(const std::string& username) const {
    std::string lowerUsername = Utils::toLowerCase(username);
    std::vector<std::string> friends;
    
    auto it = m_adjacencyList.find(lowerUsername);
    if (it != m_adjacencyList.end()) {
        for (const std::string& friendName : it->second) {
            friends.push_back(friendName);
        }
        std::sort(friends.begin(), friends.end());
    }
    
    return friends;
}

int Graph::degreesOfSeparation(const std::string& username1, const std::string& username2) const {
    std::string lower1 = Utils::toLowerCase(username1);
    std::string lower2 = Utils::toLowerCase(username2);
    
    // Check if both users exist
    if (!userExists(lower1) || !userExists(lower2)) {
        return -1;
    }
    
    // Same user
    if (lower1 == lower2) {
        return 0;
    }
    
    // BFS to find shortest path
    std::queue<std::string> q;
    std::unordered_map<std::string, int> distances;
    
    q.push(lower1);
    distances[lower1] = 0;
    
    while (!q.empty()) {
        std::string current = q.front();
        q.pop();
        
        int currentDist = distances[current];
        
        // Check all friends of current user
        auto it = m_adjacencyList.find(current);
        if (it != m_adjacencyList.end()) {
            for (const std::string& friendName : it->second) {
                // If not visited
                if (distances.find(friendName) == distances.end()) {
                    distances[friendName] = currentDist + 1;
                    
                    // Found target
                    if (friendName == lower2) {
                        return distances[friendName];
                    }
                    
                    q.push(friendName);
                }
            }
        }
    }
    
    return -1;  // No path found
}

std::vector<std::string> Graph::suggestFriends(const std::string& username, int n) const {
    std::string lowerUsername = Utils::toLowerCase(username);
    
    if (!userExists(lowerUsername) || n <= 0) {
        return std::vector<std::string>();
    }
    
    // Get user's friends
    std::unordered_set<std::string> userFriends;
    auto it = m_adjacencyList.find(lowerUsername);
    if (it != m_adjacencyList.end()) {
        userFriends = it->second;
    }
    
    // Count mutual friends for each friend of friend
    std::map<std::string, long long> mutualFriendCount;
    
    for (const std::string& friendName : userFriends) {
        auto friendIt = m_adjacencyList.find(friendName);
        if (friendIt != m_adjacencyList.end()) {
            for (const std::string& fof : friendIt->second) {
                // Skip if it's the user themselves or already a friend
                if (fof != lowerUsername && userFriends.find(fof) == userFriends.end()) {
                    mutualFriendCount[fof]++;
                }
            }
        }
    }
    
    // Convert to vector and sort
    std::vector<std::pair<std::string, long long>> candidates;
    for (const auto& pair : mutualFriendCount) {
        candidates.push_back(pair);
    }
    
    // Sort by mutual friend count (descending), then alphabetically
    std::sort(candidates.begin(), candidates.end(), 
              [](const std::pair<std::string, long long>& a, const std::pair<std::string, long long>& b) {
                  if (a.second != b.second) {
                      return a.second > b.second;  // More mutual friends first
                  }
                  return a.first < b.first;  // Alphabetical
              });
    
    // Return top N
    std::vector<std::string> suggestions;
    int limit = (n <= -1) ? candidates.size() : std::min(n, static_cast<int>(candidates.size()));
    for (int i = 0; i < limit; i++) {
        suggestions.push_back(candidates[i].first);
    }
    
    return suggestions;
}