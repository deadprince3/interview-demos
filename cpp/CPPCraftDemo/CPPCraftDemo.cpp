#include "stdafx.h"

// Project headers
#include "InMemoryDB.h"
#include "Record.h"

// Standard library
#include <algorithm>
#include <assert.h>
#include <chrono>
#include <iostream>
#include <ratio>
#include <string>
#include <vector>

// QBRecord and QBRecordCollection are declared in Record.h

// Filter a collection of records by a column and match string.
// Returns a new collection with all matching records (copying elements).
QBRecordCollection QBFindMatchingRecords(const QBRecordCollection& records, const std::string& columnName, const std::string& matchString)
{
    QBRecordCollection result;

    std::copy_if(records.begin(), records.end(), std::back_inserter(result), [&](const QBRecord& rec){
        if (columnName == "column0") {
            Id matchValue = static_cast<Id>(std::stoul(matchString));
            return matchValue == rec.column0;
        }
        else if (columnName == "column1") {
            return rec.column1.find(matchString) != std::string::npos;
        }
        else if (columnName == "column2") {
            long matchValue = std::stol(matchString);
            return matchValue == rec.column2;
        }
        else if (columnName == "column3") {
            return rec.column3.find(matchString) != std::string::npos;
        }
        else {
            return false;
        }
    });

    return result;
}

// Populate the database via the interface and use reservation to preallocate.
// This inserts records into the DB; hashes are computed on insertion.
void populateDummyData(IDataBase& db, const std::string& prefix, int numRecords)
{
    db.reserve(static_cast<size_t>(numRecords));
    for (Id i = 0; i < static_cast<Id>(numRecords); ++i)
    {
        QBRecord rec = { i, prefix + std::to_string(i), static_cast<long>(i % 100), std::to_string(i) + prefix };
        db.insert(rec);
    }
}

// Utility to create a standalone vector of dummy records.
QBRecordCollection populateDummyData(const std::string& prefix, int numRecords)
{
    QBRecordCollection data;
    data.reserve(numRecords);

    for (Id i = 0; i < static_cast<Id>(numRecords); ++i)
    {
        QBRecord rec = { i, prefix + std::to_string(i), static_cast<long>(i % 100), std::to_string(i) + prefix };
        data.emplace_back(rec);
    }

    return data;
}

int main(int argc, _TCHAR* argv[])
{
    using namespace std::chrono;

	/// Begin of original implemenetation's demo
    // prepare containers to hold reference results for comparison with DB
    QBRecordCollection filteredSet;
    QBRecordCollection filteredSet2;

    {
        // populate a bunch of data
        auto data = populateDummyData("testdata", 1000);

        // Find a record that contains and measure the perf
        auto startTimer = steady_clock::now();
        filteredSet = QBFindMatchingRecords(data, "column1", "testdata500");
        filteredSet2 = QBFindMatchingRecords(data, "column2", "24");
        std::cout << "profiler: " << double((steady_clock::now() - startTimer).count()) * steady_clock::period::num / steady_clock::period::den << std::endl;

        // make sure that the function is correct
        assert(filteredSet.size() == 1);
    }
    /// End of original implemenetation's demo

    /// Begin of new implementation's demo
    {
        // Repeat the same test using our InMemoryDB through the IDataBase interface
        InMemoryDB concreteDb;
        IDataBase& dbRef = concreteDb; // use interface reference
        populateDummyData(dbRef, "testdata", 1000);

        auto startTimerDb = steady_clock::now();
        // call concrete implementation directly to avoid virtual dispatch
        auto dbFiltered1 = concreteDb.findMatchingRecordsView("column1", "testdata500");
        auto dbFiltered2 = concreteDb.findMatchingRecordsView("column2", "24");
        std::cout << "profiler(db): " << double((steady_clock::now() - startTimerDb).count()) * steady_clock::period::num / steady_clock::period::den << std::endl;
        // validate results are same as vector-based implementation (compare counts)
        assert(dbFiltered1.size() == filteredSet.size());
        assert(dbFiltered2.size() == filteredSet2.size());
    }
    /// End of new implementation's demo

	return 0;
}

