#include "FileIOException.h"

FileIOException::FileIOException(const std::string& message)
	: GameException(message) {}