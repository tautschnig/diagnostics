
#include "library/source/util/test_logger.ts.hpp"

#include <diagnostics/frame/record.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;

Test_Logger::Test_Logger() 
    : m_records(),
      m_is_closed(0)
{
}
    
void Test_Logger::log(Record const & record)
{
    m_records.push_back(record);
}

void Test_Logger::close()
{
    ++m_is_closed;
}


TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
