
#include <diagnostics/frame/logging_facility.hpp>
#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logger.hpp>
#include <diagnostics/frame/record.hpp>

#if DIAGNOSTICS_USE_ACE == 1
#  include <ace/OS.h>
#  include <ace/Synch.h>
#endif

#include <vector>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

INTERNAL_NAMESPACE_BEGIN;

class Logging_Facility_Internal
{
private:
    typedef Logging_Facility_Internal Self;
    inline Logging_Facility_Internal()
	throw();

public:
    inline void log(Level_t const level,
		    Type_t const type,
		    ::std::string const & name,
		    ::std::string const & what,
		    char const * const base_File_Name,
		    char const * const file_Name,
		    int const line)
	throw();

    inline void register_Logger(Logger * const logger) 
	throw();
    inline void unregister_Logger(Logger * const logger) 
	throw();

    inline static Self* instance() throw();
private:
    static Self * m_instance;
    
private:
    typedef ::std::vector<Logger *> Loggers_t;
    Loggers_t m_loggers;

#if DIAGNOSTICS_USE_ACE == 1
    Pid_t m_pid;
    static int const m_hostname_Max_Len=500;
    char m_hostname[m_hostname_Max_Len];
#endif
};


Logging_Facility_Internal* Logging_Facility_Internal::m_instance=NULL;

Logging_Facility_Internal* Logging_Facility_Internal::instance()
    throw()
{
    if(m_instance!=NULL) return m_instance;
    return m_instance=new Self;
}

#if DIAGNOSTICS_USE_ACE == 1

Logging_Facility_Internal::Logging_Facility_Internal()
    throw() :
    m_pid(ACE_OS::getpid())
{
    ACE_OS::hostname(m_hostname,m_hostname_Max_Len);

    Logging_Config::set_Initial_Logger(m_loggers);
}

#else 

Logging_Facility_Internal::Logging_Facility_Internal()
    throw() 
{
    Logging_Config::set_Initial_Logger(m_loggers);
}

#endif

void Logging_Facility_Internal::log(Level_t const level,
				    Type_t const type,
				    ::std::string const & name,
				    ::std::string const & what,
				    char const * const base_File_Name,
				    char const * const file_Name,
				    int const line)
    throw()
{
#if DIAGNOSTICS_USE_ACE == 1
    ACE_Time_Value time(ACE_OS::gettimeofday());
#endif    
    Record record(level,type,name,what,base_File_Name,file_Name,line
#if DIAGNOSTICS_USE_ACE ==1
		  ,
		  m_pid,
		  ACE_OS::thr_self(),
		  time.sec(),
		  time.usec(),
		  m_hostname
#endif
		  );
    

    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());
    
    for(;current!=end;++current)
	(*current)->log(record);
}

void Logging_Facility_Internal::register_Logger(Logger * const logger) 
    throw()
{
    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    for(;current!=end;++current) {
	if(*current==logger) return;
    }
    m_loggers.push_back(logger);
}

void Logging_Facility_Internal::unregister_Logger(Logger * const logger) 
    throw()
{
    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    for(;current!=end;++current) {
	if(*current==logger) {
	    m_loggers.erase(current);
	    return;
	}
    }
    return;
}

INTERNAL_NAMESPACE_END;

#if DIAGNOSTICS_USE_ACE == 1
INTERNAL_NAMESPACE_BEGIN;
class Lock_Guard
{
private:
    typedef ACE_Recursive_Thread_Mutex Mutex_t;
    static Mutex_t *m_mutex;
    
public:
    Lock_Guard() 
	throw()
    {
	if(m_mutex==NULL) 
	    m_mutex=new Mutex_t();

	m_mutex->acquire();
    }
    ~Lock_Guard()
	throw()
    {
	m_mutex->release();
    }

    bool nesting() 
	throw()
    {
	return m_mutex->get_nesting_level()!=1;
    }
    
};

Lock_Guard::Mutex_t* Lock_Guard::m_mutex=NULL;
INTERNAL_NAMESPACE_END;

#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD \
    { INTERNAL_NAMESPACE::Lock_Guard lock_guard; \
    if(lock_guard.nesting()) { \
	return; \
    } }
#else 
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD ((void)0)
#endif

////////////////////////////////////////////////////////////////////////////////

void Logging_Facility::log(Level_t const level,
			   Type_t const type,
			   ::std::string const & name,
			   ::std::string const & what,
			   char const * const base_File_Name,
			   char const * const file_Name,
			   int const line) 
    throw()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->log
	(level,type,name,what,base_File_Name,file_Name,line);
}


void Logging_Facility::panic_log(::std::string const & name,
				 ::std::string const & what,
				 char const * const base_File_Name,
				 char const * const file_Name,
				 int const line) 
    throw()
{
    ::std::cerr << "PANIC LOG: " 
		<< name << " " 
		<< what << " [ " 
		<< base_File_Name << " "
		<< file_Name << " "
		<< line << " ]" 
		<< ::std::endl;
}

////////////////////////////////////////////////////////////////////////////////

void Logging_Config::register_Logger(Logger * const logger)
    throw()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->register_Logger(logger);
}

void Logging_Config::unregister_Logger(Logger * const logger)
    throw()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->unregister_Logger(logger);
}


void Logging_Config::init()
    throw()
{
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD;
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance();
}



    


DIAGNOSTICS_NAMESPACE_END;
