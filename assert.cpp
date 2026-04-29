#include <iostream>
#include "assert.h"

void assertEqImpl(double value, double expected, const char* _value,
		const char* _expected, int line, const char* file,
		const char* func) {
	if (value == expected) return;
	std::cerr
		<< func << ": "
		<< file << ":" << line << ": "
		<< "Assertion failed: "
		<< _value << " != " << _expected
		<< ". Got: " << value << std::endl;
	return;
}

void assertLtImpl(double value, double compareTo, const char* _value,
		const char* _compareTo, int line, const char* file,
		const char* func) {
	if (value < compareTo) return;
	std::cerr
		<< func << ": "
		<< file << ":" << line << ": "
		<< "Assertion failed: "
		<< _value << " > " << _compareTo
		<< ". Got: " << value << std::endl;
	return;
}

// #include <string>
// #include <sstream>
// void assertIoImpl(std::string input, std::string output, const char* _input,
// 		const char* _output, int line, const char* file,
// 		const char* func) {
// 	return;
// }
//
// struct IO {
// 	// original IO buffers
// 	std::streambuf* cinBuf;
// 	std::streambuf* coutBuf;
//
// 	// new IO buffers
// 	std::istringstream in;
// 	std::ostringstream out;
//
// 	IO(const std::string& input):
// 		// store old IO buffers
// 		cinBuf(std::cin.rdbuf()),
// 		coutBuf(std::cout.rdbuf()),
//
// 		// push the input into the new input buffer
// 		in(input)
// 	{
// 		// redirect IO streams to read from / write to new IO buffers
// 		std::cin.rdbuf(in.rdbuf());
// 		std::cout.rdbuf(out.rdbuf());
// 	}
//
// 	~IO() {
// 		// redirect IO streams to read from / write to original buffers
// 		std::cin.rdbuf(cinBuf);
// 		std::cout.rdbuf(coutBuf);
// 	}
// };
