#ifndef DIAGNOSTICS__EXECUTABLES__UTIL__TEST_LOGGER__HPP__INCLUDE_GUARD
#define DIAGNOSTICS__EXECUTABLES__UTIL__TEST_LOGGER__HPP__INCLUDE_GUARD

#include <diagnostics/unittest.hpp>

#include <diagnostics/frame/logger.hpp>
#include <diagnostics/frame/record.hpp>

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

class Test_Logger
    : public Logger
{
public:
    typedef ::std::vector<Record> Records_t;

    Test_Logger() 
	: m_records(),
	  m_is_closed(0)
    {
    }
    
    virtual void log(Record const & record)
    {
	m_records.push_back(record);
    }

    virtual void close()
    {
	++m_is_closed;
    }

    Records_t & records()  { return m_records; }
    int & is_closed() { return m_is_closed; }
private:
    Records_t m_records;
    int m_is_closed;
};

TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

#endif

