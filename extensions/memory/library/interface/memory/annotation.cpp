
#include <diagnostics/extensions/memory/annotation.hpp>

#include <diagnostics/extensions/memory/allocation_database.hpp>

#include <diagnostics/frame/logging_facility.hpp>

#include "library/source/to_string.hpp"

#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

UNNAMED_NAMESPACE_BEGIN;

char const * block_name(bool const log,bool const check)
{
    if(log) 
	return "[MEMORY] Logging";
    else if(check)
	return "[MEMORY] Balance";
    else 
	return "[MEMORY] Analysis";
}

UNNAMED_NAMESPACE_END;

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;

Allocation_Balance_Guard_Base::Allocation_Balance_Guard_Base(char const * const base_file_name,
							     char const * const file_name,
							     Level_t const level,
							     int const line,						     
							     bool const log,
							     bool const check) 
    : m_base_file_name(base_file_name),
      m_file_name(file_name),
      m_creation_tick(Allocation_Database::creation_tick()+1)
    
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    // obtain current balance
    Allocation_Database::balance(m_entering_total_size,m_entering_total_number);

    // log the block entry
    Logging_Facility::log
	(level,
	 TYPE_BLOCK_ENTER,
	 block_name(log,check),
	 "",
	 m_base_file_name,
	 m_file_name,
	 line);

    // activate @ref Allocation_Database (log==true -> all changes are logged)
    Allocation_Database::analysis_on(log);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Balance_Guard_Base::close(Level_t const level,
					  int const line,
					  bool const log,
					  bool const check) 
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    if(check) assert_balance(level,line,line);
    Allocation_Database::analysis_off(log);

    // log the block exit
    Logging_Facility::log
	(level,
	 TYPE_BLOCK_EXIT,
	 block_name(log,check),
	 "",
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


void Allocation_Balance_Guard_Base::assert_balance(Level_t const level,int const line,int const base_line)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    ::std::string context;
    if(base_line!=line)
	context=" (wrt. the block starting at line " + to_string(base_line)+")";
    
    ::std::size_t size;
    Tick_t number;
    Allocation_Database::balance(m_creation_tick,size,number);
    if(number>0) {
	Logging_Facility::log
	    (level,
	     TYPE_FAILED_ASSERTION,
	     "[MEMORY] Memory Leak",
	     to_string(size) + " bytes in " + to_string(number) + " blocks not deallocated"
	     +context,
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
	     "[MEMORY] Disallowed Deallocation",
	     to_string(m_entering_total_size-total_size) + " bytes in " 
	     + to_string(m_entering_total_number-total_number) + " unowned blocks deallocated"
	     + context,
	     m_base_file_name,
	     m_file_name,
	     line);
    }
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
	 "[MEMORY] Balance",
	 to_string(size) + " bytes in " 
	 + to_string(number) + " blocks currently allocated " 
	 "(wrt. the block starting at line " + to_string(base_line)+")" ,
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
	 "[MEMORY] Toal Balance",
	 to_string(size) + " bytes in " 
	 + to_string(number) + " blocks currently allocated "
	 "(wrt. the block starting at line " + to_string(base_line)+")" ,
	 m_base_file_name,
	 m_file_name,
	 line);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

INTERNAL_NAMESPACE_END;
MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;
