/*
#include "library/source/unittest/test_logging/simple_test_logger.hpp"

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

Simple_Test_Logger::Simple_Test_Logger(::std::ostream & stream) 
    throw(Test_System_Exception)
    : m_test_case_count(0),
      m_failed_test_case_count(0),
      m_invalid_test_case_count(0),
      m_stream(stream)
{
}

Simple_Test_Logger::~Simple_Test_Logger()
    throw()
{
}

void Simple_Test_Logger::reset() throw()
{
    m_test_case_count=0;
    m_failed_test_case_count=0;
    m_invalid_test_case_count=0;
}

void Simple_Test_Logger::log(Record const & record) throw()
{
    if(record.level()==LEVEL_TEST || record.type()==TYPE_FAILED_ASSERTION) {
	switch(record.type()){
	    case TYPE_TESTCASE_ENTER:
		++m_test_case_count;
		m_failures=0;
		m_invalidations=0;
		m_indentation=2;
		m_stream << "TESTCASE: " 
			 << record.name() << " " 
			 << record.what()
			 << ::std::endl;
		break;
	    case TYPE_TESTCASE_EXIT:
		if(m_invalidations!=0) {
		    m_stream << "INVALID: "
			     << m_invalidations 
			     << " invalidations counted (" 
			     << m_failures << " failure(s) occured, too)\n" 
			     << ::std::endl;
		    ++m_invalid_test_case_count;
		}
		else if(m_failures!=0) {
		    m_stream << "FAILED: "
			     << m_failures 
			     << " failure(s) counted.\n" 
			     << ::std::endl;
		    ++m_failed_test_case_count;
		}
		else 
		    m_stream << "SUCCEEDED\n" << ::std::endl;
		break;
	    case TYPE_FAILED_CHECK:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "FAILED CHECK: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_file_name() << " "
			 << record.file_name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_invalidations;
		break;
	    case TYPE_FAILED_ASSERTION:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "FAILED ASSERTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_file_name() << " "
			 << record.file_name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failures;
		break;
	    case TYPE_UNEXPECTED_EXCEPTION:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "UNEXPECTED EXCEPTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_file_name() << " "
			 << record.file_name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failures;
		break;
	    case TYPE_WRONG_EXCEPTION:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "WRONG EXCEPTION: "
			 << record.name() << " " 
			 << record.what() << " ["
			 << record.base_file_name() << " "
			 << record.file_name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failures;
		break;
	    case TYPE_MISSING_EXCEPTION:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "MISSING EXCEPTION: "
			 << record.name() << " ["
			 << record.base_file_name() << " "
			 << record.file_name() << " "
			 << record.line() << "] "
			 << ::std::endl;
		++m_failures;
	    case TYPE_TRACE_BINARY:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "trace_binary: " 
			 << record.name() << ::std::endl;
	    case TYPE_TRACE:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << "trace: "
			 << record.name() << " " 
			 << record.what() << ::std::endl;
		break;
	    case TYPE_METHOD_ENTER:
	    case TYPE_BLOCK_ENTER:
	    case TYPE_PROCEDURE_ENTER:
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << type_to_string(record.type()) << " : "
			 << record.name() << " " 
			 << record.what() << ::std::endl;
		m_indentation+=2;
		break;
	    case TYPE_PROCEDURE_EXIT:
	    case TYPE_BLOCK_EXIT:
	    case TYPE_METHOD_EXIT:
		m_indentation-=2;
		for(int i=0;i<m_indentation;++i) m_stream << ' ';
		m_stream << type_to_string(record.type()) << " : "
			 << record.name() << " " 
			 << record.what() << ::std::endl;
		break;
	    case TYPE_LOG_OPEN:
	    case TYPE_LOG_CLOSE:
		break;
	}
    }
}

void Simple_Test_Logger::close() throw()
{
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

int Simple_Test_Logger::invalid_test_case_count() const 
    throw() 
{ 
    return m_invalid_test_case_count; 
}


UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
*/
