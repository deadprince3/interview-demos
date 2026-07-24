// Record.h - shared record type for the demo
#pragma once

// Standard library
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

using Id = uint32_t;
using StringHash = std::size_t;

struct QBRecord
{
	Id column0; // unique id column
	std::string column1;
	long column2;
	std::string column3;

	// cached hashes
	StringHash column1Hash;
	StringHash column3Hash;
};

using QBRecordCollection = std::vector<QBRecord>;
