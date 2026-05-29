#include <iostream>
#include "httplib.h"
#include "SQL/sqlite3.h"
#include <string>
#include <vector>

using namespace httplib;

int callback(void* info, int size, char** arg, char** col_name) {
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	return 0;
}
int callbackIsExists(void* info, int size, char** arg, char** col_name) {
	bool* exists = static_cast<bool*>(info);
	if (size > 0) {
		*exists = true;
	}
	return 0;
}

class User {
private:
	std::string name;
	std::string email;
	std::string password;
public:
	explicit User(std::string name, std::string email, std::string password) {
		this->name = name;
		this->email = email;
		this->password = password;
	}
	bool write_to_db(sqlite3* db) {
		std::string sql = "INSERT INTO USERS (EMAIL, NAME, PASSWORD) VALUES ('" + email + "', '" + name + "', '" + password + "')";
		char* msg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &msg) == SQLITE_OK) {
			std::cout << "Ok\n";
		}
		else {
			std::cout << "Error: " << msg << std::endl;
			return 0;
		}
		return 1;
	}
	std::string get_info() {
		return email + '|' + name + '|' + password;
	}
	bool set_name(sqlite3* db, std::string name) {
		std::string sql = "UPDATE USERS SET NAME = '"+ name +"' WHERE EMAIL = '"+this->email+"';";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::cout << "Name updated successfully." << std::endl;
			this->name = name;
		}
		else {
			if (errMsg != nullptr) {
				std::cerr << "Error updating user: " << errMsg << std::endl;
				sqlite3_free(errMsg);
			}
			return 0;
		}
		return 1;
	}
	bool set_email(sqlite3* db, std::string email) {
		std::string sql = "UPDATE USERS SET EMAIL = '" + email + "' WHERE EMAIL = '" + this->email + "';";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::cout << "Email updated successfully." << std::endl;
			this->email = email;
		}
		else {
			if (errMsg != nullptr) {
				std::cerr << "Error updating user: " << errMsg << std::endl;
				sqlite3_free(errMsg);
			}
			return 0;
		}
		return 1;
	}
};
class Book {
private:
	std::string name;
	std::string author;
	int quantity;
public:
	explicit Book(std::string name, std::string author, int quantity) {
		this->name = name;
		this->author = author;
		this->quantity = quantity;
	}
	bool write_to_db(sqlite3* db) {
		std::string sql = "INSERT INTO BOOKS (NAME, AUTHOR, QUANTITY) VALUES ('" + name + "', '" + author + "', " + std::to_string(quantity) + ")";
		char* msg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &msg) == SQLITE_OK) {
			std::cout << "Ok\n";
		}
		else {
			std::cout << "Error: " << msg << std::endl;
			return 0;
		}
		return 1;
	}
	std::string get_info() {
		return name + '|' + author + '|' + std::to_string(quantity);
	}
};

class Rental {
private:
	std::string email;
	std::string bookName;
	std::string dueDate;
public:
	explicit Rental(std::string email, std::string bookName, std::string dueDate) {
		this->email = email;
		this->bookName = bookName;
		this->dueDate = dueDate;
	}

	bool write_to_db(sqlite3* db) {
		std::string sql = "INSERT INTO RENTALS (EMAIL, NAME, DUE_DATE) VALUES ('" + email + "', '" + bookName + "', '" + dueDate + "')";
		char* msg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &msg) == SQLITE_OK) {
			std::cout << "Ok\n";
		}
		else {
			std::cout << "Error: " << msg << std::endl;
			return 0;
		}
		return 1;
	}

	std::string get_info() {
		return email + '|' + bookName + '|' + dueDate;
	}
};

std::vector<Rental*> rentals;
std::vector<User*> users;
std::vector<Book*> books;
int callbackTopUsers(void* info, int size, char** arg, char** col_name) {
	std::string* response_string = static_cast<std::string*>(info);
	std::string email = "";
	std::string user_rents = "";
	std::string total_rents = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "EMAIL") {
				email = arg[i];
			}
			else if (columnName == "user_rents")
			{
				user_rents = arg[i];
			}
			else if (columnName == "total_rents")
			{
				total_rents = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	*response_string += "~" + email + "|" + user_rents + "|" + total_rents;
	return 0;
}

int callbackOrders(void* info, int size, char** arg, char** col_name) {
	std::string* response_string = static_cast<std::string*>(info);
	std::string name = "";
	std::string email = "";
	std::string quantity = "";
	std::string due_date = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "NAME") {
				name = arg[i];
			}
			else if (columnName == "EMAIL")
			{
				email = arg[i];
			}
			else if (columnName == "QUANTITY")
			{
				quantity = arg[i];
			}
			else if (columnName == "DUE_DATE")
			{
				due_date = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	*response_string += "~" + email + "|" + name + "|" + quantity + "|" + due_date;
	return 0;
}

int callbackBooksChart(void* info, int size, char** arg, char** col_name) {
	std::string* response_string = static_cast<std::string*>(info);
	std::string name = "";
	std::string count = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "NAME") {
				name = arg[i];
			}
			else if (columnName == "BOOK_COUNT")
			{
				count = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	*response_string += "~" + name + "|" + count;
	return 0;
}
int callbackTopBooks(void* info, int size, char** arg, char** col_name) {
	std::string* response_string = static_cast<std::string*>(info);
	std::string name = "";
	std::string rent_count = "";
	std::string total_rents = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "NAME") {
				name = arg[i];
			}
			else if (columnName == "rent_count")
			{
				rent_count = arg[i];
			}
			else if (columnName == "total_rents")
			{
				total_rents = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	*response_string += "~" + name + "|" + rent_count + "|" + total_rents;
	return 0;
}

int callbackBooks(void* info, int size, char** arg, char** col_name) {
	std::string name = "";
	std::string author = "";
	int quantity = 0;
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "NAME") {
				name = arg[i];
			}
			else if (columnName == "AUTHOR")
			{
				author = arg[i];
			}
			else if (columnName == "QUANTITY")
			{
				quantity = std::stoi(arg[i]);
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	books.push_back(new Book(name, author, quantity));
	std::cout << std::endl;
	return 0;
}
int callbackUsers(void* info, int size, char** arg, char** col_name) {
	std::string name = "";
	std::string email = "";
	std::string password = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "EMAIL") {
				email = arg[i];
			}
			else if (columnName == "NAME")
			{
				name = arg[i];
			}
			else if (columnName == "PASSWORD")
			{
				password = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	users.push_back(new User(name, email, password));
	std::cout << std::endl;
	return 0;
}

int callbackDueBook(void* info, int size, char** arg, char** col_name) {
	std::vector<std::string>* response_string = static_cast<std::vector<std::string>*>(info);
	std::string name = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "NAME") {
				name = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	response_string->push_back(name);
	return 0;
}
int callbackPassw(void* info, int size, char** arg, char** col_name) {
	std::string* response_string = static_cast<std::string*>(info);
	std::string passw = "";
	for (int i = 0; i < size; i++) {
		std::cout << "[" << col_name[i] << "]";
		if (arg[i] != nullptr) {
			std::cout << arg[i];
			std::string_view columnName(col_name[i]);
			if (columnName == "PASSWORD") {
				*response_string = arg[i];
			}
		}
		else {
			std::cout << "NULL";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	return 0;
}

int main()
{
	Server server;
	sqlite3* db;
	if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
		std::cout << "OK\n";
	}
	else
	{
		std::cout << "ERROR\n";
	}
	std::string reqest = "CREATE TABLE IF NOT EXISTS USERS("
		"ID INTEGER PRIMARY KEY AUTOINCREMENT,"
		"EMAIL NVARCHAR(100) UNIQUE NOT NULL,"
		"NAME NVARCHAR(100) NOT NULL,"
		"PASSWORD NVARCHAR(100) DEFAULT 'qwe' NOT NULL"
		")";
	char* errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "OK\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	reqest = "CREATE TABLE IF NOT EXISTS BOOKS("
		"ID INTEGER PRIMARY KEY AUTOINCREMENT,"
		"NAME NVARCHAR(100) UNIQUE NOT NULL,"
		"QUANTITY INTEGER CHECK(QUANTITY >= 0) NOT NULL,"
		"AUTHOR NVARCHAR(100) NOT NULL"
		")";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "OK\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	reqest = "CREATE TABLE IF NOT EXISTS RENTALS("
		"ID INTEGER PRIMARY KEY AUTOINCREMENT,"
		"EMAIL NVARCHAR(100) NOT NULL,"
		"NAME NVARCHAR(100) NOT NULL,"
		"DUE_DATE DATE NOT NULL"
		")";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "OK\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	reqest = "CREATE TABLE IF NOT EXISTS ORDERS("
		"ID INTEGER PRIMARY KEY AUTOINCREMENT,"
		"EMAIL NVARCHAR(100) NOT NULL,"
		"NAME NVARCHAR(100) NOT NULL,"
		"QUANTITY INTEGER CHECK(QUANTITY > 0) NOT NULL,"
		"DUE_DATE DATE NOT NULL"
		")";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "OK\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	//reqest =
	//	"INSERT INTO USERS (EMAIL, NAME) VALUES "
	//	"('tony.stark@hotmail.com', 'Tony Stark');";
	//msg = nullptr;
	//if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &msg) == SQLITE_OK) {
	//	std::cout << "UPDATEEEEEE\n";
	//}
	//else
	//{
	//	std::cout << "ERROR: " << msg << std::endl;
	//}
	reqest = "SELECT * FROM USERS";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "UPDATEEEEEE\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	reqest = "SELECT NAME FROM RENTALS WHERE DUE_DATE < date('now');";
	std::vector<std::string> books_due;
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), callbackDueBook, &books_due, &errMsg) == SQLITE_OK) {
		std::cout << "SELECT SUCCESS: " << books_due.size() << "\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	reqest = "DELETE FROM RENTALS WHERE DUE_DATE < date('now');";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "UPDATEEEEEE\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}
	for (std::string nameToDel : books_due) {
		reqest = "UPDATE BOOKS SET QUANTITY = QUANTITY + 1 WHERE NAME = '" + nameToDel + "';";
		errMsg = nullptr;
		if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::cout << "UPDATEEEEEE\n";
		}
		else
		{
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				sqlite3_free(errMsg);
			}
		}
	}

	reqest = "DELETE FROM ORDERS WHERE DUE_DATE < date('now');";
	errMsg = nullptr;
	if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
		std::cout << "UPDATEEEEEE\n";
	}
	else
	{
		if (errMsg != nullptr) {
			std::cout << "ERROR: " << errMsg << std::endl;
			sqlite3_free(errMsg);
		}
	}

	//reqest =
	//	"INSERT OR IGNORE INTO BOOKS (NAME, QUANTITY, AUTHOR) VALUES "
	//	"('Harry Potter', 5, 'J.K. Rowling'),"
	//	"('1984', 12, 'George Orwell'),"
	//	"('The Witcher', 3, 'Andrzej Sapkowski'),"
	//	"('The Master and Margarita', 7, 'Mikhail Bulgakov'),"
	//	"('The Hobbit', 9, 'J.R.R. Tolkien');";

	//msg = nullptr;
	//if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &msg) == SQLITE_OK) {
	//	std::cout << "UPDATEEEEEE\n";
	//}
	//else
	//{
	//	std::cout << "ERROR: " << msg << std::endl;
	//}
	//reqest = "SELECT * FROM BOOKS";
	//msg = nullptr;
	//if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &msg) == SQLITE_OK) {
	//	std::cout << "UPDATEEEEEE\n";
	//}
	//else
	//{
	//	std::cout << "ERROR: " << msg << std::endl;
	//}
	server.Post("/getUserBooksChart", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("email")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string email = req.get_param_value("email");
		std::string sql = "SELECT NAME, COUNT(*) AS BOOK_COUNT FROM RENTALS WHERE EMAIL = '"+ email +"' GROUP BY NAME;";
		std::string localOrderResp = "";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackBooksChart, &localOrderResp, &errMsg) == SQLITE_OK) {


			res.set_content(localOrderResp, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/getOrders", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("sortBy")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string sortBy = req.get_param_value("sortBy");
		std::string sql = "SELECT * FROM ORDERS";
		if (sortBy == "NAME") {
			sql += " ORDER BY NAME ASC";
		}
		else if (sortBy == "EMAIL")
		{
			sql += " ORDER BY EMAIL ASC";
		}
		else if (sortBy == "QUANTITY") {
			sql += " ORDER BY QUANTITY DESC";
		}
		else if (sortBy == "DUE_DATE") {
			sql += " ORDER BY DUE_DATE ASC";
		}
		std::string localOrderResp = "";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackOrders, &localOrderResp, &errMsg) == SQLITE_OK) {


			res.set_content(localOrderResp, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/getBooks", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("search") || !req.has_param("sortBy")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string search = req.get_param_value("search");
		std::string sortBy = req.get_param_value("sortBy");
		for (Book* b : books) {
			delete b;
		}
		books.clear();
		std::string sql = "SELECT * FROM BOOKS WHERE NAME LIKE '%" + search + "%'";
		std::cout << "LIKE" << search << std::endl;
		std::cout << "sortBy" << sortBy << std::endl;
		if (sortBy == "NAME") {
			sql += " ORDER BY NAME ASC";
		}
		else if (sortBy == "AUTHOR")
		{
			sql += " ORDER BY AUTHOR ASC";
		}
		else if (sortBy == "QUANTITY") {
			sql += " ORDER BY QUANTITY DESC";
		}
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackBooks, nullptr, &errMsg) == SQLITE_OK) {

			std::string response_text = "";
			for (Book* book : books) {
				response_text += "~" + book->get_info();
				std::cout << book->get_info();
			}

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);

		
	});
	server.Post("/getUsers", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("search") || !req.has_param("sortBy")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string search = req.get_param_value("search");
		std::string sortBy = req.get_param_value("sortBy");
		for (User* u : users) {
			delete u;
		}
		users.clear();
		std::string sql = "SELECT * FROM USERS WHERE EMAIL LIKE '%" + search + "%'";
		std::cout << "LIKE" << search << std::endl;
		std::cout << "sortBy" << sortBy << std::endl;
		if (sortBy == "NAME") {
			sql += " ORDER BY NAME ASC";
		}
		else if (sortBy == "EMAIL")
		{
			sql += " ORDER BY EMAIL ASC";
		}
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackUsers, nullptr, &errMsg) == SQLITE_OK) {

			std::string response_text = "";
			for (User* user : users) {
				response_text += "~" + user->get_info();
				std::cout << user->get_info();
			}
			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/getTopBooks", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string sql =
			"SELECT NAME, COUNT(*) AS rent_count, "
			"(SELECT COUNT(*) FROM RENTALS) AS total_rents "
			"FROM RENTALS "
			"GROUP BY NAME "
			"ORDER BY rent_count DESC "
			"LIMIT 5;";
		std::string localBookResp = "";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackTopBooks, &localBookResp, &errMsg) == SQLITE_OK) {
			std::cout <<"WWWWWWWWWWWWWWWWWWWWW" << localBookResp << "WWWWWWWWWWWWWWWWWWWWW" << std::endl;
			res.set_content(localBookResp, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/getPasswordByEmail", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("email")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string email = req.get_param_value("email");
		std::string sql =
			"SELECT PASSWORD FROM USERS WHERE EMAIL = '"+ email +"'";
		std::string pasw = "";
		char* errMsg = nullptr;
		std::cout << "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR\n" << pasw << "\n";
		if (sqlite3_exec(db, sql.c_str(), callbackPassw, &pasw, &errMsg) == SQLITE_OK) {
			std::cout << "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR\n" << pasw << "\n";
			res.set_content(pasw, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/getTopUsers", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string sql =
			"SELECT EMAIL, COUNT(*) AS user_rents, "
			"(SELECT COUNT(*) FROM RENTALS) AS total_rents "
			"FROM RENTALS "
			"GROUP BY EMAIL "
			"ORDER BY user_rents DESC "
			"LIMIT 5;";
		std::string localUserResp = "";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), callbackTopUsers, &localUserResp, &errMsg) == SQLITE_OK) {
			std::cout << "QQQQQQQQQQQQQQQQQ" << localUserResp << "QQQQQQQQQQQQQQQQQ" << std::endl;
			res.set_content(localUserResp, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/isBookExists", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string sql = "SELECT * FROM BOOKS WHERE NAME = '"+ name +"'";
		char* errMsg = nullptr;
		bool isExists = 0;
		if (sqlite3_exec(db, sql.c_str(), callbackIsExists, &isExists, &errMsg) == SQLITE_OK) {
			std::string response_text = "";
			if (isExists) {
				response_text = "1";
			}
			else {
				response_text = "0";
			}

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


	});
	server.Post("/isUserExists", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("email")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string email = req.get_param_value("email");
		std::string sql = "SELECT * FROM USERS WHERE EMAIL = '" + email + "'";
		char* errMsg = nullptr;
		bool isExists = 0;
		if (sqlite3_exec(db, sql.c_str(), callbackIsExists, &isExists, &errMsg) == SQLITE_OK) {
			std::string response_text = "";
			if (isExists) {
				response_text = "1";
			}
			else {
				response_text = "0";
			}

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/isBookInSomeone", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string sql = "SELECT * FROM RENTALS WHERE NAME = '" + name + "'";
		char* errMsg = nullptr;
		bool isExists = 0;
		if (sqlite3_exec(db, sql.c_str(), callbackIsExists, &isExists, &errMsg) == SQLITE_OK) {
			std::string response_text = "";
			if (isExists) {
				response_text = "1";
			}
			else {
				response_text = "0";
			}

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/login", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("email") || !req.has_param("password")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string email = req.get_param_value("email");
		std::string password = req.get_param_value("password");
		std::string sql = "SELECT * FROM USERS WHERE EMAIL = '" + email + "' AND PASSWORD = '"+ password +"'";
		char* errMsg = nullptr;
		bool isExists = 0;
		if (sqlite3_exec(db, sql.c_str(), callbackIsExists, &isExists, &errMsg) == SQLITE_OK) {
			std::string response_text = "";
			if (isExists) {
				response_text = "1";
			}
			else {
				response_text = "0";
			}

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/deleteBook", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string sql = "DELETE FROM ORDERS WHERE NAME = '" + name + "';";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			sql = "DELETE FROM BOOKS WHERE NAME = '" + name + "'";
			errMsg = nullptr;
			if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {

				res.set_content("1", "text/plain");
			}
			else {
				if (errMsg != nullptr) {
					std::cout << "ERROR: " << errMsg << std::endl;
					res.set_content("Database error", "text/plain");
					sqlite3_free(errMsg);
				}
			}
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/deleteUser", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("email")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string email = req.get_param_value("email");
		std::string reqest = "SELECT NAME FROM RENTALS WHERE EMAIL = '" + email + "';";
		std::vector<std::string> books_due;
		char* errMsg = nullptr;
		if (sqlite3_exec(db, reqest.c_str(), callbackDueBook, &books_due, &errMsg) == SQLITE_OK) {
			reqest = "DELETE FROM ORDERS WHERE EMAIL = '" + email + "';";
			errMsg = nullptr;
			if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
				reqest = "DELETE FROM RENTALS WHERE EMAIL = '" + email + "';";
				errMsg = nullptr;
				std::cout << "q\n";
				if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
					reqest = "DELETE FROM USERS WHERE EMAIL = '" + email + "';";
					errMsg = nullptr;
					if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
						res.set_content("1", "text/plain");
					}
					else
					{
						res.set_content("0", "text/plain");
						if (errMsg != nullptr) {
							std::cout << "ERROR: " << errMsg << std::endl;
							sqlite3_free(errMsg);
						}
					}
					for (std::string nameToDel : books_due) {
						reqest = "UPDATE BOOKS SET QUANTITY = QUANTITY + 1 WHERE NAME = '" + nameToDel + "';";
						errMsg = nullptr;
						if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
						}
						else
						{
							if (errMsg != nullptr) {
								std::cout << "ERROR: " << errMsg << std::endl;
								sqlite3_free(errMsg);
							}
						}
					}
				}
				else
				{
					if (errMsg != nullptr) {
						std::cout << "ERROR: " << errMsg << std::endl;
						sqlite3_free(errMsg);
					}
				}
			}
			else
			{
				if (errMsg != nullptr) {
					std::cout << "ERROR: " << errMsg << std::endl;
					sqlite3_free(errMsg);
				}
			}
		}
		else
		{
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/deleteOrder", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name") || !req.has_param("email") || !req.has_param("quantity") || !req.has_param("due_date")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string email = req.get_param_value("email");
		std::string due_date = req.get_param_value("due_date");
		std::string quantity = req.get_param_value("quantity");
		std::string sql = "DELETE FROM ORDERS WHERE EMAIL = '" + email + "' AND NAME = '" + name + "' AND QUANTITY = '" + quantity + "' AND DUE_DATE = '" + due_date + "';";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::cout << "GGGGGGGGGGGGGGGGGGG\n";
			res.set_content("1", "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/createBook", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name") || !req.has_param("author") || !req.has_param("quantity")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string author = req.get_param_value("author");
		int quantity = std::stoi(req.get_param_value("quantity"));
		Book* u = new Book(name, author, quantity);
		bool isOk = u->write_to_db(db);
		std::string response_text = "";
		delete u;
		if (isOk) {
			response_text = "1";
		}
		else {
			response_text = "0";
		}
		res.set_content(response_text, "text/plain");
		sqlite3_close(db);


		});
	server.Post("/createUser", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name") || !req.has_param("email") || !req.has_param("password")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string email = req.get_param_value("email");
		std::string password = req.get_param_value("password");
		User* u = new User(name, email, password);
		bool isOk = u->write_to_db(db);
		delete u;
		std::string response_text = "";
		if (isOk) {
			response_text = "1";
		}
		else {
			response_text = "0";
		}
		res.set_content(response_text, "text/plain");
		sqlite3_close(db);


		});
	server.Post("/createRental", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name") || !req.has_param("email") || !req.has_param("due_date")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string quantity = "1";
		if (req.has_param("quantity")) {
			quantity = req.get_param_value("quantity");
		}
		std::string name = req.get_param_value("name");
		std::string email = req.get_param_value("email");
		std::string due_date = req.get_param_value("due_date");
		std::string response_text = "";
		std::string sql = "UPDATE BOOKS SET QUANTITY = QUANTITY - "+ quantity +" WHERE NAME = '" + name + "'";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("0", "text/plain");
				sqlite3_free(errMsg);
			}
			sqlite3_close(db);
			return;
		}
		for (int i = 0; i < std::stoi(quantity); i++) {
			Rental* r = new Rental(email, name, due_date);
			bool isOk = r->write_to_db(db);
			delete r;
			if (isOk) {
				response_text = "1";
			}
			else {
				response_text = "0";
				break;
			}
		}
		std::cout << response_text << std::endl;
		res.set_content(response_text, "text/plain");
		sqlite3_close(db);


		});
	server.Post("/createOrder", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("name") || !req.has_param("email") || !req.has_param("quantity") || !req.has_param("due_date")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string name = req.get_param_value("name");
		std::string email = req.get_param_value("email");
		std::string due_date = req.get_param_value("due_date");
		std::string quantity = req.get_param_value("quantity");
		std::string sql = "INSERT INTO ORDERS (EMAIL, NAME, QUANTITY, DUE_DATE) VALUES ('" + email + "', '" + name + "', '" + quantity + "', '" + due_date + "')";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::cout << "GGGGGGGGGGGGGGGGGGG\n";
			res.set_content("1", "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/updateBook", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("Oldname") || !req.has_param("name") || !req.has_param("author") || !req.has_param("quantity")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string oldName = req.get_param_value("Oldname");
		std::string name = req.get_param_value("name");
		std::string author = req.get_param_value("author");
		std::string quantity = req.get_param_value("quantity");
		std::string sql = "UPDATE RENTALS SET NAME = '" + name + "' WHERE NAME = '" + oldName + "'";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sql = "UPDATE ORDERS SET NAME = '" + name + "' WHERE NAME = '" + oldName + "'";
		errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::string response_text = "1";

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sql = "UPDATE BOOKS SET NAME = '"+ name +"', AUTHOR = '"+ author +"', QUANTITY = "+ quantity +" WHERE NAME = '" + oldName + "'";
		errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::string response_text = "1";

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	server.Post("/updateUser", [](const Request& req, Response& res) {
		res.set_header("Access-Control-Allow-Origin", "*");
		if (!req.has_param("Oldemail") || !req.has_param("email") || !req.has_param("name") || !req.has_param("password")) {
			res.set_content("No name provided", "text/plain");
			return;
		}
		sqlite3* db;
		if (sqlite3_open("librory.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string oldEmail = req.get_param_value("Oldemail");
		std::string email = req.get_param_value("email");
		std::string name = req.get_param_value("name");
		std::string password = req.get_param_value("password");
		std::string sql = "UPDATE RENTALS SET EMAIL = '" + email + "' WHERE EMAIL = '" + oldEmail + "'";
		char* errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sql = "UPDATE ORDERS SET EMAIL = '" + email + "' WHERE EMAIL = '" + oldEmail + "'";
		errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::string response_text = "1";

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sql = "UPDATE USERS SET NAME = '" + name + "', EMAIL = '" + email + "', PASSWORD = '" + password + "' WHERE EMAIL = '" + oldEmail + "'";
		errMsg = nullptr;
		if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK) {
			std::string response_text = "1";

			res.set_content(response_text, "text/plain");
		}
		else {
			if (errMsg != nullptr) {
				std::cout << "ERROR: " << errMsg << std::endl;
				res.set_content("Database error", "text/plain");
				sqlite3_free(errMsg);
			}
		}
		sqlite3_close(db);


		});
	std::cout << "Server started with 9090, local post\n";
	server.listen("127.0.0.1", 9090);
}