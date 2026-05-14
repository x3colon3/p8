#include "Nlp.h"
#include <iostream>
#include <fstream>

namespace NLP {
	const int BUFFER_MAX = 256;

	bool checkFile(const char* filename, std::fstream& fs) {
		if (!fs) {
			std::cerr <<
				"No such file: `" << filename << "`." <<
				std::endl;
			return false;
		}
	
		if (!fs.is_open()) {
			std::cerr <<
				"Could not open file: `" <<
				filename <<
				"` for reading." <<
				std::endl;
			return false;
		}
		return true;
	}

	bool isWhitespace(char c) {
		return (
			c == ' ' ||
			c == '\n' ||
			c == '\t' ||
			c == '\0' ||
			c == '\n'
		);
	}

	bool isAlphanum(char c) {
		return (
			(c >= '0' && c <= '9') ||
			(c >= 'a' && c <= 'z') ||
			(c >= 'A' && c <= 'Z')
		);
	}

	/**
	 * Advances the stream cursor through whitespace, starting from the
	 * current position.
	 *
	 * Terminates when a non-whitespace char or EOF is encountered.
	 * Positions the cursor at the first char of the next token.
	 *
	 * @param fs Stream to read from.
	 * @return Number of characters consumed from the stream.
	 */
	unsigned int consumeWhitespace(std::fstream& fs) {
		char c;
                unsigned int length = 0;
                fs.get(c);

		while (fs.get(c) && isWhitespace(c)) {
			++length;
		}
		
		if (fs.bad()) {
			std::cerr << "Fatal stream error." << std::endl;
			return 0;
		}
		
		if (fs && !fs.eof()) {
			fs.unget();
		}

		return length;
	}

	/**
	* Advances the stream cursor through the next token, terminates when
	* whitespace or EOF is encountered.
	*
	* If buffer is not NULL, the token is copied into it and
	* null-terminated.
	*
	* On success, positions the cursor at the delimiter character following
	* the token.
                *
	* @param fs Stream to read from.
	* @param buffer Optional destination buffer.
	* @return Length of the token read, or 0 on failure.
	*/
	unsigned int consumeToken(std::fstream& fs, char* buffer = NULL) {
                unsigned int length = 0;
		unsigned int bufPos = 0;
		char c;
                fs.get(c);

		while (fs.get(c) && !isWhitespace(c)) {
			if (buffer && bufPos >= BUFFER_MAX - 1) {
				std::cerr <<
					"Word in file exceeded " <<
					"BUFFER_MAX (" <<
					BUFFER_MAX <<
					")" <<
					std::endl;

				buffer[0] = '\0';

				fs.clear();
				fs.seekg(-length, std::ios::cur);

				return 0;
			}
			if (buffer) {
				buffer[bufPos] = c;
				++bufPos;
			}
			++length;
		}
		if (buffer) {
			buffer[bufPos] = '\0';
		}
		
                
		if (fs.bad()) {
			std::cerr << "Fatal stream error." << std::endl;
			return 0;
		}
		
		return length;
	}


	void sanitise(const char* src, char* dest) {
		if (!src || !dest) return;

		while (*src != '\0') {
			if (isAlphanum(*src) || *src == '-') {
				*dest = *src;
				++dest;
			}
			++src;
		}
		*dest = '\0';
	}

	int countTokens(const char* filename) {
		std::fstream fs;
		int n = 0;

		fs.open(filename, std::ios::in);
		if (!checkFile(filename, fs)) {
			return 0;
		}

		char buf[BUFFER_MAX];
		char buf2[BUFFER_MAX];
		
		unsigned int length = consumeToken(fs, buf);
                unsigned int lengthWs = consumeWhitespace(fs);
		while (length > 0 && lengthWs > 0) {
                        std::cout << length << std::endl;
                        std::cout << lengthWs << std::endl << std::endl;

			sanitise((const char*) buf, buf2);
			std::cout << buf2 << std::endl;
                
			length = consumeToken(fs, buf);
                        lengthWs = consumeWhitespace(fs);
                        fs.unget();
                        
        


		}

		fs.close();
		return n;
	}
	
}
