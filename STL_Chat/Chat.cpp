#include "Chat.h"
#include <iostream>

void Chat::addUser(string& user_login, string& user_password, string& user_name) {
	users.emplace_back(_lastUserId, user_login, user_password, user_name);
    usersIdName.insert({ _lastUserId, user_name });
	_lastUserId++;
}

void Chat::setCurrentUserIndex(int value) {
    _currentUserIndex = value;
}

bool Chat::login() {
    int currentUserIndex;
    string currentUserLogin;
    string currentUserPassword;

    cout << "Введите логин:" << endl;
    cin >> currentUserLogin;
    currentUserIndex = this->findUserByLogin(currentUserLogin);
    if (currentUserIndex < 0) {
        cout << "Пользователь с таким логином не зарегистрирован!" << endl;
        system("pause");
        system("cls");
        return false;
    }
    else {
        cout << "Введите пароль:" << endl;
        cin >> currentUserPassword;
        if (users[currentUserIndex].password != currentUserPassword) {
            cout << "Неверный пароль!" << endl;
            system("pause");
            system("cls");
            return false;
        }
        else {
            system("cls");
            _currentUserIndex = currentUserIndex;
            cout << this->getUserName(currentUserIndex) << ", добро пожаловать в чат!" << endl;
            system("pause");
            system("cls");
            return true;
        }
    }
}

int Chat::findUserByName(string& name) {
    vector<User>::const_iterator it = users.cbegin();
    for (int i = 0; i < users.size(); i++) {
        if (name == users[i].name) {
            return i;
        }
    }
    return -1;
}

int Chat::findUserByLogin(string& login) {
    for (int i = 0; i < users.size(); i++) {
        if (login == users[i].login) {
            return i;
        }
    }
    return -1;
}

int Chat::getUserId(int index) const {
    return users[index].id;
}

string Chat::getUserName(int index) const {
    return users[index].name;
}

int Chat::getFilledUsersCount() const {
    return users.size();
}

void Chat::addNewMessage() {
	system("cls");
	char tip = 0;
	string message = "";
	string destName = "";

	cout << "Введите сообщение:" << endl;
	cin >> message;

	cout << "1 - отправить в общий чат" << endl;
	cout << "2 - отправить пользователю" << endl;
	cin >> tip;
	switch (tip) {
	case '1':
		messages.emplace_back(getUserId(_currentUserIndex), -1, message);
		cout << "Сообщение успешно отправлено!" << endl;
		break;
	case '2':
		cout << "Введите имя получателя" << endl;
		cin >> destName;

		int destIndex = findUserByName(destName);
		if (destIndex < 0) {
			cout << "Сообщение не отправлено! Имя получателя не найдено" << endl;
		}
		else {
			messages.emplace_back(getUserId(_currentUserIndex), getUserId(destIndex), message);
			cout << "Сообщение успешно отправлено!" << endl;
		}
		break;
	}
	system("pause");
	system("cls");
}

void Chat::printPublicMessages() {
	system("cls");
	for (int i{ 0 }; i < messages.size(); i++) {
		if (messages[i].recieverId == -1) {
			cout << "[" << usersIdName[messages[i].senderId] << "] писал <" << messages[i].text << ">" << endl;
		}
	}
	system("pause");
	system("cls");
}

void Chat::printPrivateMessages() {
	system("cls");
	for (int i{ 0 }; i < messages.size(); i++) {
		if (getUserId(_currentUserIndex) == messages[i].senderId) {
			cout << "Вы писали [" << usersIdName[messages[i].recieverId] << "] <" << messages[i].text << ">" << endl;
		}
		if (getUserId(_currentUserIndex) == messages[i].recieverId) {
			cout << "[" << usersIdName[messages[i].senderId] << "] писал Вам <" << messages[i].text << ">" << endl;
		}
	}
	system("pause");
	system("cls");
}