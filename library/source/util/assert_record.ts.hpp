
#ifndef DIAGNOSTICS__SOURCE__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD
#define DIAGNOSTICS__SOURCE__UTIL__ASSERT_RECORD_TS___INCLUDE_GUARD

#include <diagnostics/frame/record.hpp>

#define TEST_ASSERT_RECORD(LEVEL,TYPE,NAME,WHAT,BASE,FILE,LINE) do {\
    TEST_ASSERT(Test_Exception,current->level()==LEVEL); \
    TEST_ASSERT(Test_Exception,current->type()==TYPE); \
    TEST_ASSERT(Test_Exception,current->name()==NAME); \
    TEST_ASSERT(Test_Exception,current->what()==WHAT); \
    TEST_ASSERT(Test_Exception,current->base_file_name()==BASE); \
    TEST_ASSERT(Test_Exception,current->file_name()==FILE); \
    TEST_ASSERT(Test_Exception,current->line()==LINE); } while(false)

#define TEST_ASSERT_RECORD1(LEVEL,TYPE,NAME,WHAT) do {\
    TEST_ASSERT(Test_Exception,current->level()==LEVEL); \
    TEST_ASSERT(Test_Exception,current->type()==TYPE); \
    TEST_ASSERT(Test_Exception,current->name()==NAME); \
    TEST_ASSERT(Test_Exception,current->what()==WHAT); } while(false)

#endif
