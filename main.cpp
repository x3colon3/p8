#include <iostream>
#include "Nlp.h"

template<typename V, typename E>
void assertEqImpl(V value, E expected, const char* _value,
	const char* _expected, int line, const char* file, const char* func);

#define ASSERT_EQ(value, expected) assertEqImpl((value), (expected), #value,\
	#expected, __LINE__, __FILE__, __func__)

template <typename V, typename E>
void assertEqImpl(V value, E expected, const char* _value,
	const char* _expected, int line, const char* file, const char* func)
{
	if (value == (V) expected) return;
	std::cerr
		<< func << ": "
		<< file << ":" << line << ": "
		<< "Assertion failed: "
		<< _value << " != " << _expected
		<< ". Got: " << value << std::endl;
}

template void assertEqImpl<int, int>(int, int, const char*, const char*, int,
	const char*, const char*);

int main() {
	ASSERT_EQ(1,1);
	std::cout << NLP::countTokens("bash.txt") << std::endl;
	return 0;
}
