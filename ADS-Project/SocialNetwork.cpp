/*=============Social_Network===================================================*
 *                                                                                                                                                                                         *
 *   Definitions of the function members of the Social_Network class declared                                                                *
 *   in SocialNetwork.h .                                                                                                                                                      *
 *                                                                                                                                                                                         *
===========================================================================*/

#include "SocialNetwork.h"
#include <iostream>
#include <cctype>
#include <queue>

using namespace std;

// Constructor
SocialNetwork::SocialNetwork() {}

// Check if the network is empty
bool SocialNetwork::isEmpty() const
{
    return userNames.empty();
}

// Validate username: at least one letter, all characters must be alphanumeric
bool SocialNetwork::isValidUsername(const string &name) const
{
    if (name.empty())
        return false;

    bool hasLetter = false;
    for (int i = 0; i < static_cast<int>(name.size()); ++i)
    {
        char c = name[i];
        if (isalpha(c))
            hasLetter = true;
        else if (!isdigit(c))
            return false; // not alphanumeric
    }
    return hasLetter;
}

// Check if a user exists
bool SocialNetwork::userExists(const string &name) const
{
    if (name.empty())
        return false;

    string target = name;
    for (int i = 0; i < (int)target.size(); ++i)
    {
        target[i] = static_cast<char>(tolower(target[i]));
    }

    int n = (int)userNames.size();
    for (int i = 0; i < n; ++i)
    {
        string cand = userNames[i];
        for (int j = 0; j < (int)cand.size(); ++j)
        {
            cand[j] = static_cast<char>(tolower(cand[j]));
        }
        if (cand == target)
            return true;
    }
    return false;
}

// findUserIndex: return the index of name in userNames (case-insensitive), or –1 if not found
int SocialNetwork::findUserIndex(const string &name) const
{
    if (name.empty())
        return -1;

    string target = name;
    for (int i = 0; i < (int)target.size(); ++i)
    {
        target[i] = static_cast<char>(std::tolower(target[i]));
    }

    int n = (int)userNames.size();
    for (int i = 0; i < n; ++i)
    {
        string cand = userNames[i];
        for (int j = 0; j < (int)cand.size(); ++j)
        {
            cand[j] = static_cast<char>(std::tolower(cand[j]));
        }
        if (cand == target)
            return i;
    }
    return -1;
}

// Add a new user
bool SocialNetwork::addUser(const string &name)
{
    if (!isValidUsername(name))
    {
        cerr << "[Error] addUser: username must be at least 3 characters, "
                "letters and digits only, and contain at least one letter.\n";
        return false;
    }

    if (userExists(name))
    {
        cerr << "[Error] addUser: user \"" << name << "\" already exists.\n";
        return false;
    }

    userNames.push_back(name);
    return true;
}

// Check if a friendship (a,b) or (b,a) exists
bool SocialNetwork::friendshipExists(int a, int b) const
{
    // Bounds-check to prevent undefined behavior
        if (a < 0 || b < 0 || a >= static_cast<int>(userNames.size()) ||
            b >= static_cast<int>(userNames.size()))
        {
            return false;
        }
    
    int m = static_cast<int>(friendships.size());
    for (int i = 0; i < m; ++i)
    {
        const FriendEdge &edge = friendships[i];
        if ((edge.userIndex == a && edge.friendIndex == b) ||
            (edge.userIndex == b && edge.friendIndex == a))
        {
            return true;
        }
    }
    return false;
}

// Add a friendship between two users
bool SocialNetwork::addFriendship(const string &name1, const string &name2)
{
    if (name1 == name2)
    {
        cerr << "[Error] addFriendship: cannot friend oneself.\n";
        return false;
    }

    int idx1 = findUserIndex(name1);
    int idx2 = findUserIndex(name2);
    if (idx1 < 0)
    {
        cerr << "[Error] addFriendship: " << name1 << " not found.\n";
        return false;
    }

    if (idx2 < 0)
    {
        cerr << "[Error] addFriendship: " << name2 << " not found.\n";
        return false;
    }

    if (friendshipExists(idx1, idx2))
    {
        cerr << "[Error] addFriendship: \"" << name1
             << "\" and \"" << name2 << "\" are already friends.\n";
        return false;
    }

    FriendEdge fe;
    if (idx1 < idx2)
    {
        fe.userIndex = idx1;
        fe.friendIndex = idx2;
    }
    else
    {
        fe.userIndex = idx2;
        fe.friendIndex = idx1;
    }

    friendships.push_back(fe);
    return true;
}

// Remove the friendship between two users
bool SocialNetwork::removeFriendship(const string &name1, const string &name2)
{
    if (name1 == name2)
    {
        cerr << "[Error] removeFriendship: cannot unfriend oneself.\n";
        return false;
    }

    int idx1 = findUserIndex(name1);
    int idx2 = findUserIndex(name2);
    if (idx1 < 0)
    {
        cerr << "[Error] removeFriendship:" << name1 << " not found.\n";
        return false;
    }

    if (idx2 < 0)
    {
        cerr << "[Error] addFriendship: " << name2 << " not found.\n";
        return false;
    }
    if (!friendshipExists(idx1, idx2))
    {
        cerr << "[Error] removeFriendship: no existing friendship between \""
             << name1 << "\" and \"" << name2 << "\".\n";
        return false;
    }

    int m = static_cast<int>(friendships.size());
    for (int i = 0; i < m; ++i)
    {
        int a = friendships[i].userIndex;
        int b = friendships[i].friendIndex;
        if ((a == idx1 && b == idx2) || (a == idx2 && b == idx1))
        {
            // shift left
            for (int j = i; j + 1 < m; ++j)
            {
                friendships[j] = friendships[j + 1];
            }
            friendships.resize(m - 1);
            return true;
        }
    }

    return false;
}

// Delete a user and all their connections
bool SocialNetwork::removeUser(const string &name)
{
    if (name.empty())
    {
        cerr << "[Error] removeUser: name cannot be empty.\n";
        return false;
    }

    int idx = findUserIndex(name);
    if (idx < 0)
    {
        cerr << "[Error] removeUser: user \"" << name << "\" not found.\n";
        return false;
    }

    // 1) Remove all friendships involving idx
    int m = static_cast<int>(friendships.size());
    int i = 0;
    while (i < m)
    {
        int a = friendships[i].userIndex;
        int b = friendships[i].friendIndex;
        if (a == idx || b == idx)
        {
            for (int j = i; j + 1 < m; ++j)
            {
                friendships[j] = friendships[j + 1];
            }
            friendships.resize(m - 1);
            --m;
        }
        else
        {
            ++i;
        }
    }

    // 2) Remove the user name
    int n = static_cast<int>(userNames.size());
    for (int j = idx; j + 1 < n; ++j)
    {
        userNames[j] = userNames[j + 1];
    }
    userNames.resize(n - 1);

    // 3) Adjust all remaining indices
    for (int k = 0; k < m; ++k)
    {
        if (friendships[k].userIndex > idx)
        {
            --friendships[k].userIndex;
        }
        if (friendships[k].friendIndex > idx)
        {
            --friendships[k].friendIndex;
        }
    }

    return true;
}

// getShortestFriendPath
vector<string> SocialNetwork::getShortestFriendPath(const string &from, const string &to) const
{
    int start = findUserIndex(from);
    int end = findUserIndex(to);
    if (start == -1 || end == -1)
        return {};
    int n = static_cast<int>(userNames.size());
    vector<bool> visited(n, false);
    vector<int> prev(n, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        // Gather all neighbors (friends)
        vector<int> neighbors;
        for (const FriendEdge &e : friendships)
        {
            if (e.userIndex == curr)
                neighbors.push_back(e.friendIndex);
            else if (e.friendIndex == curr)
                neighbors.push_back(e.userIndex);
        }

        for (int neighbor : neighbors)
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                prev[neighbor] = curr;
                q.push(neighbor);

                if (neighbor == end)
                {
                    vector<string> path;
                    for (int at = end; at != -1; at = prev[at])
                        path.insert(path.begin(), userNames[at]);
                    return path;
                }
            }
        }
    }

    return {};
}

// check if they areFriends
bool SocialNetwork::areFriends(const string &name1, const string &name2) const
{
    int index1 = findUserIndex(name1);
    int index2 = findUserIndex(name2);

    if (index1 == -1)
    {
        cout << name1 << " not found.\n";
        return false;
    }

    if (index2 == -1)
    {
        cout << name2 << " not found.\n";
        return false;
    }

    return friendshipExists(index1, index2);
}

vector<string> SocialNetwork::recommendFriends(const string &name, int k) const
{
    // Runtime validation
    if (name.empty())
    {
        cerr << "[Error] recommendFriends: name cannot be empty.\n";
        return vector<string>();
    }
    int idx = findUserIndex(name);
    if (idx < 0)
    {
        cerr << "[Error] recommendFriends: user \"" << name << "\" not found.\n";
        return vector<string>();
    }
    if (k < 1)
    {
        cerr << "[Error] recommendFriends: k must be at least 1.\n";
        return vector<string>();
    }

    int n = static_cast<int>(userNames.size());
    int m = static_cast<int>(friendships.size());

    // Build adjacency list without push_back
    vector<int> degree(n, 0);
    for (int i = 0; i < m; ++i)
    {
        degree[friendships[i].userIndex]++;
        degree[friendships[i].friendIndex]++;
    }
    vector<vector<int>> adj(n);
    for (int i = 0; i < n; ++i)
    {
        adj[i].resize(degree[i]);
    }
    vector<int> position(n, 0);
    for (int i = 0; i < m; ++i)
    {
        int a = friendships[i].userIndex;
        int b = friendships[i].friendIndex;
        adj[a][position[a]++] = b;
        adj[b][position[b]++] = a;
    }

    //  Mark existing friends (and self)
    vector<bool> isFriend(n, false);
    for (int i = 0; i < static_cast<int>(adj[idx].size()); ++i)
    {
        isFriend[adj[idx][i]] = true;
    }
    isFriend[idx] = true;

    // Count mutual friends
    vector<int> mutualCount(n, 0);
    for (int i = 0; i < static_cast<int>(adj[idx].size()); ++i)
    {
        int friendId = adj[idx][i];
        for (int j = 0; j < static_cast<int>(adj[friendId].size()); ++j)
        {
            int neighbor = adj[friendId][j];
            if (!isFriend[neighbor])
            {
                mutualCount[neighbor]++;
            }
        }
    }

    // Gather candidates (two-pass)
    int candidateCount = 0;
    for (int j = 0; j < n; ++j)
    {
        if (!isFriend[j] && mutualCount[j] > 0)
        {
            candidateCount++;
        }
    }
    if (candidateCount == 0)
    {
        return vector<string>();
    }
    vector<int> candidates(candidateCount);
    {
        int pos = 0;
        for (int j = 0; j < n; ++j)
        {
            if (!isFriend[j] && mutualCount[j] > 0)
            {
                candidates[pos++] = j;
            }
        }
    }

    // Sort by mutualCount desc, then name asc
    for (int i = 0; i + 1 < candidateCount; ++i)
    {
        for (int j = i + 1; j < candidateCount; ++j)
        {
            int u = candidates[i];
            int v = candidates[j];
            if (mutualCount[v] > mutualCount[u] || (mutualCount[v] == mutualCount[u] && userNames[v] < userNames[u]))
            {
                int tmp = candidates[i];
                candidates[i] = candidates[j];
                candidates[j] = tmp;
            }
        }
    }

    // Build result up to k entries (no push_back)
    int limit = (k < candidateCount ? k : candidateCount);
    vector<string> result(limit);
    for (int i = 0; i < limit; ++i)
    {
        result[i] = userNames[candidates[i]];
    }
    return result;
}

// getShortestPathAvoiding
vector<string> SocialNetwork::getShortestPathAvoiding(
    const string &from,
    const string &to,
    const vector<string> &blacklist) const
{
    int start = findUserIndex(from);
    int end = findUserIndex(to);
    if (start == -1 || end == -1)
        return {};

    // Convert blacklist usernames to their indices
    vector<int> blockedIndexes;
    for (const string &name : blacklist)
    {
        int idx = findUserIndex(name);
        if (idx != -1)
            blockedIndexes.push_back(idx);
    }

    // If start or end are blocked, return empty
    for (int b : blockedIndexes)
    {
        if (b == start || b == end)
            return {};
    }

    int n = static_cast<int>(userNames.size());
    vector<bool> visited(n, false);
    vector<int> prev(n, -1);

    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        // Collect all friends of curr
        vector<int> neighbors;
        for (const FriendEdge &e : friendships)
        {
            if (e.userIndex == curr)
                neighbors.push_back(e.friendIndex);
            else if (e.friendIndex == curr)
                neighbors.push_back(e.userIndex);
        }

        for (int neighbor : neighbors)
        {
            // Skip blacklisted or already visited
            bool isBlocked = false;
            for (int b : blockedIndexes)
            {
                if (neighbor == b)
                {
                    isBlocked = true;
                    break;
                }
            }
            if (!visited[neighbor] && !isBlocked)
            {
                visited[neighbor] = true;
                prev[neighbor] = curr;
                q.push(neighbor);

                if (neighbor == end)
                {
                    // Reconstruct path
                    vector<string> path;
                    for (int at = end; at != -1; at = prev[at])
                        path.insert(path.begin(), userNames[at]);
                    return path;
                }
            }
        }
    }

    // No valid path
    return {};
}

// Print the network
void SocialNetwork::printNetwork(ostream &out) const
{
    out << "\n========= Social Network ("
        << static_cast<int>(userNames.size())
        << " users) ============\n";

    int n = static_cast<int>(userNames.size());
    int m = static_cast<int>(friendships.size());
    for (int i = 0; i < n; ++i)
    {
        out << userNames[i] << ": ";
        bool first = true;
        for (int j = 0; j < m; ++j)
        {
            int friendIdx = -1;
            if (friendships[j].userIndex == i)
            {
                friendIdx = friendships[j].friendIndex;
            }
            else if (friendships[j].friendIndex == i)
            {
                friendIdx = friendships[j].userIndex;
            }
            if (friendIdx >= 0)
            {
                if (!first)
                {
                    out << ", ";
                }
                out << userNames[friendIdx];
                first = false;
            }
        }
        out << "\n";
    }
}

/*** Output Operator Overload ***/
ostream &operator<<(ostream &out, SocialNetwork &network)
{
    network.printNetwork(out);
    return out;
}

/*** Input Operator Overload ***/
istream &operator>>(istream &in, SocialNetwork &network)
{
    string line;
    while (getline(in, line))
    {
        // find comma
        int splitPos = -1;
        for (int i = 0; i < static_cast<int>(line.size()); ++i)
        {
            if (line[i] == ',')
            {
                splitPos = i;
                break;
            }
        }
        if (splitPos < 0)
            continue;  

        // build the first name
        string nameA;
        for (int j = 0; j < splitPos; ++j)
            nameA += line[j];

        // build the second name
        string nameB;
        for (int j = splitPos + 1; j < static_cast<int>(line.size()); ++j)
            nameB += line[j];

        network.addUser      (nameA);
        network.addUser      (nameB);
        network.addFriendship(nameA, nameB);
    }

    return in;
}
