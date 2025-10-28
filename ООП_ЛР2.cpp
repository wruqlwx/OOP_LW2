#include <iostream>
#include <map>
#include <string>

using namespace std;

struct Client {
	string fullName;
	int age;
	string email;
	string phoneNumber;
};

class DatabaseClient {
private:
	map <string, Client> database;
public:
	DatabaseClient() {
		cout << "Соединение с сервером установлено" << endl;
	}
	~DatabaseClient() {
		cout << "Соединение с сервером закрыто" << endl;
	}

	void addClient(const Client& client) {
		database[client.email] = client;
		cout << "Клиент " << client.fullName << " добавлен." << endl;
	}

	void findClient(const string& email) {
		if (database.count(email)) {
			Client c = database[email];
			cout << "--- Найден клиент ---" << endl;
			cout << "ФИО: " << c.fullName << endl;
			cout << "Возраст: " << c.age << endl;
			cout << "Email: " << c.email << endl;
			cout << "Телефон: " << c.phoneNumber << endl;
		}
		else {
			cout << "Клиент с email '" << email << "' не найден." << endl;
		}
	}

	void deleteClient(const string& email) {
		if (database.erase(email)) {
			cout << "Клиент с email '" << email << "' удален." << endl;
		}
		else {
			cout << "Клиент с email '" << email << "' не найден." << endl;
		}
	}
};

Client createClientFromInput() {
	Client newClient;
	cout << "Введите ФИО клиента: ";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	getline(cin, newClient.fullName);
	cout << "Введите возраст: ";
	cin >> newClient.age;

	cout << "Введите email: ";
	cin >> newClient.email;

	cout << "Введите номер телефона: ";
	cin >> newClient.phoneNumber;

	return newClient;
}


int main()
{
	setlocale(LC_ALL, "Russian");
	DatabaseClient clientDB;
	int choice;
	string email;
	Client client1{ "Капитонов Станислав Александрович", 19, "scufosta@yandex.ru", "8(800)555-35-35" };
	clientDB.addClient(client1);
	while (true) {
		cout << "\n--- Меню ---" << endl;
		cout << "1. Добавить нового клиента" << endl;
		cout << "2. Найти клиента по email" << endl;
		cout << "3. Удалить клиента по email" << endl;
		cout << "4. Выйти" << endl;
		cout << "Выберите действие: ";
		cin >> choice;

		switch (choice) {
		case 1:
			clientDB.addClient(createClientFromInput());
			break;
		case 2:
			cout << "Введите email клиента для поиска: ";
			cin >> email;
			clientDB.findClient(email);
			break;
		case 3:
			cout << "Введите email клиента для удаления: ";
			cin >> email;
			clientDB.deleteClient(email);
			break;
		case 4:
			cout << "Выход из программы." << endl;
			return 0;
		default:
			cout << "Неверный выбор. Попробуйте еще раз." << endl;
		}
	}
	return 0;
}