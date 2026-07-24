// IDataBase.h - pure virtual interface for an in-memory DB
#pragma once

// Standard library
#include <functional>
#include <optional>

// Project headers
#include "Record.h"

class IDataBase
{
public:
	using Record = QBRecord;
	using RecordCollection = QBRecordCollection;
	using Predicate = std::function<bool(const Record&)>;
	using Id = ::Id;

	virtual ~IDataBase() = default;

	virtual void reserve(size_t size) = 0;

	virtual bool insert(const Record& rec) = 0;

	virtual RecordCollection findMatchingRecords(const std::string& columnName, const std::string& matchString) = 0;

	virtual bool deleteRecordByID(unsigned int id) = 0;
};

