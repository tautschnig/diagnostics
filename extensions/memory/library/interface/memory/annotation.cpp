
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
      m_creation_tick(Allocation_Database::creation_tick()+1)
    
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database::balance(m_entering_total_size,m_entering_total_number);
    Allocation_Database::check_on(log);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::balance(Level_t const level,int const line,bool const check,bool const log)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(check) {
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
	::std::size_t total_size;
	Tick_t total_number;
	Allocation_Database::balance(total_size,total_number);
	// compensating for leak
	total_size-=size; 
	total_number-=number; 
	// total_number<=m_number_blocks (we do not assert -- but if
	// this condition is not met something wired happened (we are
	// single threaded)).
	if(total_number!=m_entering_total_number) {
	    Logging_Facility::log
		(level,
		 TYPE_FAILED_ASSERTION,
		 "[MEMORY] DISALLOWED DESTRUCTION",
		 to_string(m_entering_total_size-total_size) + " bytes in " 
		 + to_string(m_entering_total_number-total_number) + " unowned blocks deallocated",
		 m_base_file_name,
		 m_file_name,
		 line);
	}
    }
    Allocation_Database::check_off(log);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::log_balance(Level_t const level,int const line,int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(m_creation_tick,size,number);
    Logging_Facility::log
	(level,
	 TYPE_TRACE,
	 "[MEMORY] Balance (wrt. line "
	 +to_string(base_line)+")",
	 to_string(size) + " bytes in " + to_string(number) + " blocks currently allocated",
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::log_total_balance(Level_t const level,int const line, int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(size,number);
    Logging_Facility::log
	(level,
	 TYPE_TRACE,
	 "[MEMORY] Toal Balance (wrt. line "
	 +to_string(base_line)+")",
	 to_string(size) + " bytes in " + to_string(number) + " blocks currently allocated",
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;
