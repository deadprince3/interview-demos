
#pragma once

#include <vector>

// Project headers
#include "IDataBase.h"


class InMemoryDB : public IDataBase
{
public:
	InMemoryDB() = default;
	explicit InMemoryDB(size_t reserveSize) { m_records.reserve(reserveSize); }

	// IDataBase implementation
	void reserve(size_t size) override;
	bool insert(const Record& rec) override;
	IDataBase::RecordCollection findMatchingRecords(const std::string& columnName, const std::string& matchString) override;
	bool deleteRecordByID(unsigned int id) override;

private:
	IDataBase::RecordCollection m_records;

public:
	// Non-locking view-based matcher that returns pointers into m_records.
	// This avoids copies and virtual call overhead when caller knows the concrete type.
	std::vector<const Record*> findMatchingRecordsView(const std::string& columnName, const std::string& matchString);
};

