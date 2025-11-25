#ifndef FILE_IO_EXCEPTION_H
#define FILE_IO_EXCEPTION_H

#include <string>
#include "GameException.h"

class FileIOException : public GameException {
public:
	explicit FileIOException(const std::string& message);
};

#endif // FILE_IO_EXCEPTION_H