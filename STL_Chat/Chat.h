#pragma once
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Message {
	int senderId;
	int recieverId;
	string text;

	Message(int _senderId, int _recieverId, const string& _text) : senderId(_senderId), recieverId(_recieverId), text(_text) {}
};

struct User {
	int id;
	string login;
	string password;
	string name;

	User(int _id, const string& _login, const string& _password, const string& _name) : id(_id), login(_login), password(_password), name(_name) {}
};

class Chat
{
public:
	Chat() = default;
	
	void addUser(string& user_login, string& user_password, string& user_name);
	void setCurrentUserIndex(int index);

	bool login();

	int findUserByName(string& name);
	int findUserByLogin(string& login);

	int getUserId(int index) const;
	string getUserName(int index) const;
	int getFilledUsersCount() const;

	void addNewMessage();
	void printPublicMessages();
	void printPrivateMessages();

private:
	int _currentUserIndex = -1;
	int _lastUserId = 1;
	vector<User> users;
	vector<Message> messages;
	unordered_map<int, string> usersIdName;
};