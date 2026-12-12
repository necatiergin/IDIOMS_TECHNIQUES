#include <iostream>
#include <functional>
#include <utility>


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

template <typename F>
void execute_with_handling(F&& func)
{
	try {
		std::invoke(std::forward<F>(func));
	}
	catch (...) {
		handle_exception();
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
	execute_with_handling(f1);

	std::cout << "[1] main is running\n";

	execute_with_handling(f2);

	std::cout << "[2] main is running\n";

	execute_with_handling(f3);

	std::cout << "[3] main is running\n";
}
