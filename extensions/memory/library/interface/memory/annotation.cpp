
#include <diagnostics/extensions/memory/annotation.hpp>

#include <diagnostics/extensions/memory/allocation_database.hpp>

#include <diagnostics/frame/logging_facility.hpp>

#include "library/source/to_string.hpp"

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Allocation_Balance_Guard_Base::Allocation_Balance_Guard_Base(char const * const base_file_name,
							     char const * const file_name,
							     bool const log) 
    : m_base_file_name(base_file_name),
      m_file_name(file_name),
      m_creation_tick(Allocation_Database::creation_tick())
    
{
    Allocation_Database::check_on(log);
}

void Allocation_Balance_Guard_Base::balance(Level_t const level,int const line,bool const check,bool const log)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database::check_off(log);
    if(!check) return;
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(m_creation_tick,size,number);
    if(number>0) {
	Logging_Facility::log
	    (level,
	     TYPE_FAILED_ASSERTION,
	     "[MEMORY] LEAK",
	     to_string(size) + " bytes in " + to_string(number) + " blocks not deallocated",
	     m_base_file_name,
	     m_file_name,
	     line);
    }
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;
