
#include <diagnostics/extensions/memory/allocation_database.hpp>

#include <diagnostics/frame/logging_facility.hpp>
#include <diagnostics/unittest/test_system/internal_code_guard.hpp>

#include "library/source/allocation_record.hpp"

#include "library/source/to_string.hpp"

#include <map>

#include <cstdlib>

DIAGNOSTICS_NAMESPACE_BEGIN;
MEMORY_NAMESAPCE_BEGIN;

using ::diagnostics::memory::internal::to_string;

#define MEMORY_LOG(TYPE,NAME,WHAT) Logging_Facility::log(LEVEL_AUDIT,TYPE,NAME,WHAT,"","",0)

class Allocation_Database_Implementation
{
    typedef ::std::map<void*,Allocation_Record> Allocations_t;
    typedef Allocation_Database_Implementation Self;
    
    int m_log_nesting;
    static int m_check_nesting;
    Tick_t m_creation_tick;
    Allocations_t m_allocations;
    ::std::size_t m_size;
private:
    friend class Allocation_Database;
    
    Allocation_Database_Implementation()
	:  m_log_nesting(0),
	   m_creation_tick(0),
	   m_allocations(),
	   m_size(0)
    {
    }

    static Self * m_instance;
public:
    static inline Allocation_Database_Implementation* instance()
    {
	if(m_instance==NULL) 
	    m_instance=new Self;
	return m_instance;
    }

    inline void register_new_call(void * const p, ::std::size_t const len) 
    {
	m_allocations[p]=Allocation_Record(len,++m_creation_tick);
	m_size+=len;
	if(m_log_nesting!=0)
	    MEMORY_LOG(TYPE_TRACE,
		       "[MEMORY] Allocation",
		       "Block:" + to_string(p)
		       + " Size: " + to_string(len)
		       + " Tick:" + to_string(m_creation_tick));
    }
    inline void register_delete_call(void * const p) 
    {
	Allocations_t::iterator const pos(m_allocations.find(p));
	if(pos==m_allocations.end()) 
	    MEMORY_LOG(TYPE_FAILED_ASSERTION,
		      "[MEMORY] Deallocation of unkown block",
		      "Block:" + to_string(p));
	else {
	    m_size-=pos->second.m_len;
	    if(m_log_nesting!=0)
		MEMORY_LOG(TYPE_TRACE,"[MEMORY] Deallocation",
			   "Block:" + to_string(p)
			   + " Size: " + to_string(pos->second.m_len)
			   + " Tick:" + to_string(pos->second.m_creation_tick));
	    m_allocations.erase(pos);
	}
    }

    inline void balance(::std::size_t & size,
			Tick_t & number)
    {
	size=m_size;
	number=m_allocations.size();
    }

    inline void balance(Tick_t const start_from,
			::std::size_t & size,
			Tick_t & number)
    {
	size=0;
	number=0;
	Allocations_t::const_iterator begin(m_allocations.begin());
	Allocations_t::const_iterator const end(m_allocations.end());
	for(;begin!=end;++begin) {
	    if(start_from<=begin->second.m_creation_tick) {
		++number;
		size+=begin->second.m_len;
	    }
	}
    }

    inline void reset()
    {
	if(m_log_nesting!=0)
	    MEMORY_LOG(TYPE_TRACE,
		       "[MEMORY] Reset",
		       "old tick: "+to_string(m_creation_tick)
		       +" number of blocks: "+to_string(m_allocations.size())
		       +" total size: "+to_string(m_size));
	m_allocations=Allocations_t();
	m_creation_tick=0;
	m_size=0;
    }

    inline void check_on(bool const logging)
    {
	++m_check_nesting;
	if(logging) ++m_log_nesting;

	if(m_log_nesting!=0) 
	    MEMORY_LOG(TYPE_TRACE,"[MEMORY] check_on",
		       "check_nesting: " + to_string(m_check_nesting)
		       +" log_nesting: " + to_string(m_log_nesting));
    }
    
    inline void check_off(bool const logging)
    {
	if(m_log_nesting!=0) 
	    MEMORY_LOG(TYPE_TRACE,"[MEMORY] check_off",
		       "check_nesting: " + to_string(m_check_nesting-1)
		       +" log_nesting: " + to_string(logging ? (m_log_nesting-1) : m_log_nesting));

	--m_check_nesting;
	// we reset the database if no checking/logging is going on
	if(m_check_nesting==0) reset();
	if(logging) --m_log_nesting;
    }
   
    inline Tick_t creation_tick()
    {
	return m_creation_tick;
    }    
};

Allocation_Database_Implementation* Allocation_Database_Implementation::m_instance=NULL;
int Allocation_Database_Implementation::m_check_nesting=0;

////////////////////////////////////////////////////////////////////////////////

void Allocation_Database::register_new_call(void* const p,size_t const len) 
{
    if(Allocation_Database_Implementation::m_check_nesting==0) return;
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER;
    Allocation_Database_Implementation::instance()->register_new_call(p,len);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT;
}

void Allocation_Database::register_delete_call(void* const p) 
{
    if(Allocation_Database_Implementation::m_check_nesting==0) return;
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_ENTER;
    Allocation_Database_Implementation::instance()->register_delete_call(p);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_NONNESTED_EXIT;
}

void Allocation_Database::balance(Tick_t const start_from,
				  ::std::size_t & size,
				  Tick_t & number)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database_Implementation::instance()->balance(start_from,size,number);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Database::balance(::std::size_t & size,
				  Tick_t & number)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database_Implementation::instance()->balance(size,number);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


void Allocation_Database::reset()
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database_Implementation::instance()->reset();
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Database::check_on(bool const logging)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database_Implementation::instance()->check_on(logging);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

void Allocation_Database::check_off(bool const logging)
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    Allocation_Database_Implementation::instance()->check_off(logging);
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}

Tick_t Allocation_Database::creation_tick()
{
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_ENTER;
    return Allocation_Database_Implementation::instance()->creation_tick();
    DIAGNOSTICS_UNITTEST_INTERNAL_CODE_EXIT;
}


MEMORY_NAMESAPCE_END;
DIAGNOSTICS_NAMESPACE_END;


