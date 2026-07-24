#include "stdafx.h"

#include <algorithm>
#include <string>
#include <functional>

#include "InMemoryDB.h"

// Reserve space for the internal record vector to avoid reallocations.
void InMemoryDB::reserve(size_t size)
{
	m_records.reserve(size);
}

// Insert a new record if the id is not already present.
// Also compute and cache string hashes for faster future comparisons.
bool InMemoryDB::insert(const Record& rec)
{
	auto it = std::find_if(m_records.begin(), m_records.end(), [&](const Record& r) { return r.column0 == rec.column0; });
	if (it != m_records.end()) {
		return false; // duplicate id
	}

	// Compute and store cached string hashes for faster string comparisons later
	Record r = rec; // make a mutable copy
	r.column1Hash = std::hash<std::string>{}(r.column1);
	r.column3Hash = std::hash<std::string>{}(r.column3);
	m_records.push_back(std::move(r));
	return true;
}

// Find all records matching the query and return a collection of copies.
// Uses cached string hashes as a fast-path for equality checks, with a
// substring fallback to preserve the original behavior.
IDataBase::RecordCollection InMemoryDB::findMatchingRecords(const std::string& columnName, const std::string& matchString)
{
	IDataBase::RecordCollection result;

	// Precompute hash for the match string when searching string columns
	std::size_t matchHash = 0;
	bool haveMatchHash = false;
	if (columnName == "column1" || columnName == "column3") {
		matchHash = std::hash<std::string>{}(matchString);
		haveMatchHash = true;
	}

	for (const auto& rec : m_records)
	{
		bool matched = false;
		if (columnName == "column0") {
			Id matchValue = static_cast<Id>(std::stoul(matchString));
			matched = (matchValue == rec.column0);
		}
		else if (columnName == "column1") {
			if (haveMatchHash && rec.column1Hash == matchHash) {
				if (rec.column1 == matchString) matched = true;
			}
			if (!matched && rec.column1.find(matchString) != std::string::npos) matched = true;
		}
		else if (columnName == "column2") {
			long matchValue = std::stol(matchString);
			matched = (matchValue == rec.column2);
		}
		else if (columnName == "column3") {
			if (haveMatchHash && rec.column3Hash == matchHash) {
				if (rec.column3 == matchString) matched = true;
			}
			if (!matched && rec.column3.find(matchString) != std::string::npos) matched = true;
		}

		if (matched) result.emplace_back(rec);
	}

	return result;
}

// Fast non-owning view: return pointers to matching records inside the DB.
// Caller must not modify the DB while holding these pointers.
std::vector<const InMemoryDB::Record*> InMemoryDB::findMatchingRecordsView(const std::string& columnName, const std::string& matchString)
{
	std::vector<const Record*> result;
	result.reserve(16);

	std::size_t matchHash = 0;
	bool haveMatchHash = false;
	if (columnName == "column1" || columnName == "column3") {
		matchHash = std::hash<std::string>{}(matchString);
		haveMatchHash = true;
	}

	for (const auto& rec : m_records)
	{
		bool matched = false;
		if (columnName == "column0") {
			Id matchValue = static_cast<Id>(std::stoul(matchString));
			matched = (matchValue == rec.column0);
		}
		else if (columnName == "column1") {
			if (haveMatchHash && rec.column1Hash == matchHash) {
				if (rec.column1 == matchString) matched = true;
			}
			if (!matched && rec.column1.find(matchString) != std::string::npos) matched = true;
		}
		else if (columnName == "column2") {
			long matchValue = std::stol(matchString);
			matched = (matchValue == rec.column2);
		}
		else if (columnName == "column3") {
			if (haveMatchHash && rec.column3Hash == matchHash) {
				if (rec.column3 == matchString) matched = true;
			}
			if (!matched && rec.column3.find(matchString) != std::string::npos) matched = true;
		}

		if (matched) result.push_back(&rec);
	}

	return result;
}

// Delete a record by id. Returns true if a record was removed.
bool InMemoryDB::deleteRecordByID(unsigned int id)
{
	auto it = std::find_if(m_records.begin(), m_records.end(), [&](const Record& r) { return r.column0 == id; });
	if (it == m_records.end()) return false;
	m_records.erase(it);
	return true;
}
