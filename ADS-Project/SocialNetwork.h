/* Author: Baraa Othman - Aya Kobtan                                                                                        */
/* Project in CSIS217 Spring 25-26                                                                                               */
/* April 21-2025                                                                                                                            */

/*=======SocialNetwork.h=====================================================
*
* This header file defines the SocialNetwork class, which manages a list of
* users and their friendships. The data structure is based on:
*    - a vector of usernames
*    - a vector of FriendEdge structs representing friendships
*
* Basic operations include:
*    - Constructor to initialize an empty social network
*    - Username validation and user existence check
*    - Adding and removing users
*    - Creating and removing friendships
*    - Checking friendships
*    - Finding shortest paths of friendship connections
*    - Recommending friends based on mutual connections
*    - Displaying the full social network
*
* Public Functions:
*    - SocialNetwork() : constructor
*    - bool isValidUsername(const string &name) const
*    - bool addUser(const string &name)
*    - bool userExists(const string &name) const
*    - bool addFriendship(const string &name1, const string &name2)
*    - bool removeFriendship(const string &name1, const string &name2)
*    - bool removeUser(const string &name)
*    - vector<string> getShortestFriendPath(const string &from, const string &to)
*    - vector<string> getShortestPathAvoiding(const string &from, const string &to, const vector<string> &blacklist)
*    - bool areFriends(const string &name1, const string &name2) const
*    - vector<string> recommendFriends(const string &name, int k) const
*    - void printNetwork() const
*
* Private Functions:
*    - int findUserIndex(const string &name) const
*    - bool friendshipExists(int a, int b) const
===========================================================================*/

#ifndef SOCIALNETWORK_H
#define SOCIALNETWORK_H

#include <vector>
#include <string>
#include <iostream>
using namespace std;
using std::string;
using std::vector;

/** Represents a friendship between two users by storing their indices in the user list. */
struct FriendEdge
{
    int userIndex;   //< index of one user
    int friendIndex; //< index of the other user
};

class SocialNetwork
{
    /*Private Variables*/
    private:
        int findUserIndex(const string &name) const;
        bool friendshipExists(int a, int b) const;
        vector<string> userNames;       //< list of user names
        vector<FriendEdge> friendships; //< edge list

        /*Public Functions*/
    public:
        /* no-arg constructor that instanciates an empty SocialNetwork    */
        SocialNetwork();

        bool isEmpty() const;
        /******************************************************************************************
         * Purpose: Check if the social network is empty                                                              *
         *                                                                                                                                        *
         * Precondition: None                                                                                                        *
         *                                                                                                                                        *
         * Postcondition: Returns true if there are no users in the network                                  *
         *******************************************************************************************/

        bool isValidUsername(const string &name) const;
        /******************************************************************************************
         * Purpose: Check whether a username is valid
         *                                                                                                                                     *
         * Precondition: name is non‑empty                                                                                 *
         *                                                                                                                                       *
         * Postcondition: -Returns true if all characters are alphanumeric (letters or digits)
         *           -Must contain at least one letter                                                            *
         *******************************************************************************************/

        bool addUser(const string &name);
        /******************************************************************************************
         * Purpose: Add a new user                                                                                              *
         *                                                                                                                                       *
         * Precondition: name is valid and not already present                                                    *
         *                                                                                                                                       *
         * Postcondition: name appended to userNames; returns true on success
         *            on failure, prints an error and returns false                                           *
         ******************************************************************************************/

        bool userExists(const string &name) const;
        /******************************************************************************************
         * Purpose: Check if a user exists                                                                                       *
         *                                                                                                                                        *
         * Precondition: name is a valid string                                                                               *
         *                                                                                                                                        *
         * Postcondition: Returns true if name is in userNames                                                    *
         ********************************************************************************************/

        bool addFriendship(const string &name1, const string &name2);
        /******************************************************************************************
         * Purpose: Create a friendship between two users                                                          *
         *                                                                                                                                        *
         * Precondition:                                                                                                                  *
         *   - name1 != name2                                                                                                       *
         *   - both names exist                                                                                                       *
         *   - no existing friendship                                                                                                *
         *                                                                                                                                        *
         * Postcondition:                                                                                                                *
         *   - a new FriendEdge{min,max} appended to friendships                                              *
         *   - return true on success, false otherwise                                                                     *
         *******************************************************************************************/

        bool removeFriendship(const string &name1, const string &name2);
        /******************************************************************************************
         * Purpose: Remove the friendship between two users                                                     *
         *                                                                                                                                        *
         * Precondition:                                                                                                                  *
         *   - name1 != name2                                                                                                       *
         *   - both names exist                                                                                                       *
         *   - friendship exists                                                                                                        *
         *                                                                                                                                       *
         * Postcondition:                                                                                                               *
         *   - That FriendEdge is erased from friendships                                                             *
         *   - Return  true on success, false otherwise                                                                   *
         *******************************************************************************************/

        bool removeUser(const string &name);
        /******************************************************************************************
         * Purpose: Delete a user and all their connections                                                          *
         *                                                                                                                                        *
         * Precondition:                                                                                                                  *
         *   - name is non‑empty                                                                                                   *
         *   - name exists in userNames                                                                                         *
         *                                                                                                                                        *
         * Postcondition:                                                                                                                *
         *   - userNames entry removed                                                                                        *
         *   - all FriendEdges touching that user removed                                                            *
         *   - remaining FriendEdge indices adjusted down by 1                                                  *
         *   - return true on success, false otherwise                                                                     *
         *******************************************************************************************/

        vector<string> getShortestFriendPath(const string &from, const string &to) const;
        /******************************************************************************************
         * Purpose: Find the shortest path of friendship connections between two users.           *
         *                                                                                                                                        *
         * Precondition: Both usernames must exist in the network.                                            *
         *                                                                                                                                        *
         * Postcondition: Returns a vector of usernames representing the path, or empty if       *
         *               no path exists. Also prints error messages if users are not found.                  *
         *******************************************************************************************/

        bool areFriends(const string &name1, const string &name2) const;
        /******************************************************************************************
         * Purpose: Check if two users are friends                                                                         *
         *                                                                                                                                        *
         * Precondition: Both names exist in userNames                                                              *
         *                                                                                                                                        *
         * Postcondition: Returns true if there is a friendship between them                               *
         ******************************************************************************************/

        vector<string> recommendFriends(const string &name, int k) const;
        /******************************************************************************************
         * Purpose: Recommend up to k non-friends for name to follow,                                   *
         *          ranked by descending number of mutual friends.                                               *
         *                                                                                                                                        *
         * Precondition:                                                                                                                  *
         *   - name is non-empty                                                                                                   *
         *   - userExists(name) is true                                                                                             *
         *   - k ≥ 1                                                                                                                          *
         *                                                                                                                                        *
         * Postcondition:                                                                                                                *
         *   - Returns a vector of at most k usernames,                                                                 *
         *     sorted by mutual-friend count (desc), then name (asc).                                            *
         *   - If no candidates, returns empty vector.                                                                     *
         *******************************************************************************************/

        vector<string> getShortestPathAvoiding(const string &from, const string &to,
                                                                        const vector<string> &blacklist) const;
        /******************************************************************************************
         * Purpose: Find the shortest friend path from 'from' to 'to', avoiding blacklisted users *
         *                                                                                                                                       *
         * Precondition: All usernames must exist in the network                                                *
         *                                                                                                                                        *
         * Postcondition: Returns a list of usernames forming the shortest valid path,or empty  *
         *                         list if no path exists                                                                                *
         *******************************************************************************************/

        void printNetwork(ostream &out) const;
        /******************************************************************************************
         * Purpose: Print all users and their friends                                                                       *
         *                                                                                                                                        *
         * Precondition: None                                                                                                        *
         *                                                                                                                                        *
         * Postcondition: Network printed to stdout                                                                     *
         *******************************************************************************************/

}; //--- end of class SocialNetwork


/*** Output Operator Overload ***/
ostream &operator<<(ostream &out, const SocialNetwork &network);
/***********************************************************************************************
 * Purpose: To print the contents of the SocialNetwork.                                                         *
 *                                                                                                                                              *
 * Precondition: The output stream and the SocialNetwork object to be                               *
 *                       printed must be provided.                                                                             *
 *                                                                                                                                              *
 * Postcondition: Displays the users and friendships stored in the network.                          *
 ***********************************************************************************************/

/*** Input Operator Overload ***/
istream &operator>>(istream &in, SocialNetwork &network);
/***********************************************************************************************
 * Purpose: To read and populate the contents of a SocialNetwork instance.                         *
 *                                                                                                                                               *
 * Precondition: The input stream from which the SocialNetwork data will                             *
 *                        be read and the SocialNetwork object where the read data will be stored   *
 *                        must be provided.                                                                                          *
 *                                                                                                                                               *
 * Postcondition: Populates the SocialNetwork with the input data and                                  *
 *                         returns the input stream.                                                                               *
 ************************************************************************************************/
#endif // SOCIALNETWORK_H
