#include <iostream>

class NetworkException {
	//...
};

class FileException {
	//...
};

class DatabaseException {
	//...
};


void handle_exception()
{
	try {
		throw; //rethrow statement
	}
	catch (const NetworkException&) {
		std::cout << "NetworkException is handled\n";
	}
	catch (const FileException&) {
		std::cout << "FileException is handled\n";
	}
	catch (const DatabaseException&) {
		std::cout << "DatabaseException is handled\n";
	}
}

void f1()
{
	throw FileException{};
}

void f2()
{
	throw DatabaseException{};
}

void f3()
{
	throw NetworkException{};
}


int main()
{
	try {
		f1();
	}
	catch (const NetworkException&) {
		std::cout << "NetworkException is handled\n";
	}
	catch (const FileException&) {
		std::cout << "FileException is handled\n";
	}
	catch (const DatabaseException&) {
		std::cout << "DatabaseException is handled\n";
	}

	std::cout << "[1] main is running\n";


	try {
		f2();
	}
	catch (const NetworkException&) {
		std::cout << "NetworkException is handled\n";
	}
	catch (const FileException&) {
		std::cout << "FileException is handled\n";
	}
	catch (const DatabaseException&) {
		std::cout << "DatabaseException is handled\n";
	}

	std::cout << "[2] main is running\n";


	try {
		f3();
	}
	catch (const NetworkException&) {
		std::cout << "NetworkException is handled\n";
	}
	catch (const FileException&) {
		std::cout << "FileException is handled\n";
	}
	catch (const DatabaseException&) {
		std::cout << "DatabaseException is handled\n";
	}
	std::cout << "[3] main is running\n";
}
