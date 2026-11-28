// background fo idionm
#include <string>

int convert(const std::string&);
double convert(const std::string&); // Error - not overloading
long convert(const std::string&);   // Error - not overloading

// if it were possible

int main()
{
	int ival = convert("123");
	double dval = convert("3.14");
	long lval = convert("456");
}
