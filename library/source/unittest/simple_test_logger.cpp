
#include "library/source/unittest/simple_test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Simple_Test_Logger::Simple_Test_Logger(::std::ostream & stream) 
    throw(Test_System_Exception)
    : m_test_case_count(0),
      m_failed_test_case_count(0),
      m_stream(stream)
{
}

Simple_Test_Logger::~Simple_Test_Logger()
{
}

void Simple_Test_Logger::log(Record const & record) throw()
{
    if(record.level()==level_test) {
	switch(record.type()){
	    case type_testcase_enter:
		++m_test_case_count;
		m_failure=0;
		m_stream << "TESTCASE: " 
			 << record.name() << " " 
			 << record.what()
			 << ::std::endl;
		break;
	    case type_testcase_exit:
		if(m_failure!=0) {
		    m_stream << "FAILED: "
			     << m_failure 
			     << " failures counted.\n" 
			     << ::std::endl;
		    ++m_failed_test_case_count;
		}
		else 
		    m_stream << "SUCCEEDED\n" << ::std::endl;
		break;
	    case type_missing_exception:
	    case type_failed_assertion:
		m_stream << "FAILED ASSERTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_File_Name() << " "
			 << record.file_Name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failure;
		break;
	    case type_unexpected_exception:
		m_stream << "UNEXPECTED EXCEPTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_File_Name() << " "
			 << record.file_Name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failure;
		break;
	    case type_wrong_exception:
		m_stream << "WRONG EXCEPTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_File_Name() << " "
			 << record.file_Name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failure;
		break;
	    case type_trace:
		m_stream << "trace: "
			 << record.name() << " " 
			 << record.what() << ::std::endl;
		break;
	    case type_block_enter:
	    case type_block_exit:
	    case type_procedure_enter:
	    case type_procedure_exit:
	    case type_method_enter:
	    case type_method_exit:
	    case type_trace_binary:
		break;
	}
    }
}

int Simple_Test_Logger::test_case_count() const 
    throw() 
{ 
    return m_test_case_count; 
}

int Simple_Test_Logger::failed_test_case_count() const 
    throw() 
{ 
    return m_failed_test_case_count; 
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
