/**
 * @file "library/interface/logger/stream_logger.t.cpp"
 * @brief [LEVEL: alpha] testing @ref Stream_Logger
 *
 * $Id: stream_logger.t.cpp,v 1.1 2003/05/08 13:12:19 christian Exp $
 *
 * @author Christian Schallhart
 */
#include <diagnostics/unittest.hpp>

#include <diagnostics/logger/stream_logger.hpp>

// used components
#include <diagnostics/frame/record.hpp>

// test support
#include "library/source/util/to_string.hpp"

#include <sstream>

#define TEST_COMPONENT_NAME Stream_Logger
#define TEST_COMPONENT_NAMESPACE diagnostics

/**
 * @brief two records to play with -- assembly_cstr
 */
#if DIAGNOSTICS_SYSTEM_CALLS_ENABLED == 1
#  define RECORD_1 \
    Record r1(LEVEL_TEST,TYPE_TESTCASE_ENTER,"name","what","base","file",1,2,3,4,5,"host")
#  define RECORD_2 \
    Record r2(LEVEL_AUDIT,TYPE_TESTCASE_EXIT,"name1","what1","base1","file1",2,3,4,5,6,"host1")
#else 
#  define RECORD_1 \
    Record r1(LEVEL_TEST,TYPE_TESTCASE_ENTER,"name","what","base","file",1)
#  define RECORD_2 \
    Record r2(LEVEL_AUDIT,TYPE_TESTCASE_EXIT,"name1","what1","base1","file1",2)
#endif


DIAGNOSTICS_NAMESPACE_BEGIN;
TEST_NAMESPACE_BEGIN;
TEST_COMPONENT_TEST_NAMESPACE_BEGIN;
using namespace ::diagnostics::unittest;

void all_methods(Test_Data & data)
{
    using ::diagnostics::internal::to_string;

    RECORD_1;
    RECORD_2;

    // we assume that the operator<< works as it should.
    ::std::string const sr1(to_string(r1)+"\n");
    ::std::string const sr1r2(to_string(r1)+"\n"+to_string(r2)+"\n");

    ::std::ostringstream stream;
    Stream_Logger logger(stream);

    // log the first and check
    logger.log(r1);
    TEST_ASSERT(Test_Exception,sr1==stream.str());

    // log the second and check
    logger.log(r2);
    TEST_ASSERT(Test_Exception,sr1r2==stream.str());

    // close and check the stream
    logger.close();
    TEST_ASSERT(Test_Exception,sr1r2==stream.str());
}

void log_1024_1024(Test_Data & data)
{
    RECORD_1;

    ::std::string buffer;
    buffer.resize(1024*128*256);
    for(int i=0;i<8;++i) {
	::std::ostringstream stream(buffer);
	Stream_Logger logger(stream);
	for(int j=0;j<1024*128;++j) logger.log(r1);
    }
}


TEST_COMPONENT_TEST_NAMESPACE_END;
TEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

TEST_SUITE_BEGIN;
TEST_NORMAL_CASE(&all_methods,LEVEL_PROD);
TEST_NONFCT_CASE(&log_1024_1024,30);
TEST_SUITE_END;

TEST_SUITE_RUN;
