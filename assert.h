#ifndef ASSERT_H
#define ASSERT_H

#ifndef NDEBUG

void assertEqImpl(double value, double expected, const char* _value,
		  const char* _expected, int line, const char* file, const char* func);
void assertLtImpl(double value, double compareTo, const char* _value,
		  const char* _compareTo, int line, const char* file, const char* func);
// I really would've liked to implement this but it requires std::sstream so 
// thanks :D
// void assertIoImpl(std::string input, std::string output, const char* _input,
// 	const char* _output, int line, const char* file, const char* func);


#define ASSERT_EQ(value, expected) \
	assertEqImpl((value), (expected), #value, #expected, \
	__LINE__, __FILE__, __func__)

#define ASSERT_LT(value, compareTo) \
	assertLtImpl((value), (compareTo), #value, #compareTo, \
	__LINE__, __FILE__, __func__)
#define ASSERT_IO(input, output) ((void)0)
/*
#define ASSERT_IO(input, output) \
	assertIoImpl((input), (output), #input, #output, \
	__LINE__, __FILE__, __func__)
*/

#else

#define ASSERT_EQ(value, expected) ((void)0)
#define ASSERT_LT(value, compareTo) ((void)0)
#define ASSERT_IO(input, output) ((void)0)

#endif
#endif
