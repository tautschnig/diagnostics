/**
 * @file
 * $Id: logging_facility.cpp,v 1.5 2003/03/16 02:43:06 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief Implementation of Logging_Facility and of Logging_Config
 */

#include <diagnostics/frame/logging_facility.hpp>
#include <diagnostics/frame/logging_config.hpp>
#include <diagnostics/frame/logger.hpp>
#include <diagnostics/frame/record.hpp>
#include <diagnostics/macros/panic_log.hpp>

#include <cstdlib> // for atexit

#include <sstream>

#if DIAGNOSTICS_USE_ACE == 1
#  include <ace/OS.h>
#  include <ace/Synch.h>
#endif

#include <vector>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;

char const * Logging_Config_Exception::name() const 
    throw()
{
    return "Logging_Config_Exception";
}


INTERNAL_NAMESPACE_BEGIN;

class AVOID_WARNING_FRIEND;

/**
 * @brief The Implementation of @ref Logging_Config and @ref Logging_Facility
 *
 * This class implements both, the config and the facility. However,
 * it leaves the mutexing open -- it handled by the the methods of
 * these two classes directly with the help of the @ref Lock_Guard
 *
 * @nosubgrouping
 */
class Logging_Facility_Internal
{
    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Singleton Implementation
     * @{
     */
private:
    typedef Logging_Facility_Internal Self;

    /**
     * @brief Initializes the logging framework
     *
     * Fetches pid, hostname and startup time from the system.  Calls
     * @ref set_initial_logger to obtain the initial set of loggers sends
     * them a @ref type_log_open message. 
     *
     * @throw never throws -- it aborts on problems after using @ref
     * DIAGNOSTICS_PANIC_LOG.
     */
    Logging_Facility_Internal()
	throw();

    /**
     * @brief Shuts the logging framework down
     *
     * Sends a @ref type_log_close to all loggers, calls their @ref
     * Logger::close method and unregisters them.
     *
     * @throw never throws -- it tries to go on and calls @ref
     * DIAGNOSTICS_PANIC_LOG
     */
    ~Logging_Facility_Internal()
	throw();

    /**
     * @brief To avoid warning since cstr and dstr are both private.
     */
    friend class AVOID_WARNING_FRIEND;

public:
    /**
     * @brief Singleton implementation
     *
     * It is registering @ref atexit_handler -- however,
     * I have to check out the phoenix behavior.
     */
    inline static Self* instance();
private:
    static Self * m_instance;

    /**
     * @brief delete @ref m_instance
     *
     * @todo make it clean -- phoenix pattern
     */
    static void atexit_handler();
    /* @} */

    ////////////////////////////////////////////////////////////////////////////////
    /**
     * @name Logging_Facility and Logging_Config support
     * @{
     */
public:
    /**
     * @brief Construts a @ref Record and sends to each register @ref
     * Logger. This method is the inner implementation of @ref
     * Logging_Facility::log.
     *
     * It has no try/catch -- that's at the level of @ref Logging_Facility::log,
     * i.e., a panic_log is wrapped around. All other specs are identical.
     *
     * This method should never throw -- if the registered loggers do
     * not throw, it will not throw.
     */
    inline void log(Level_t const level,
		    Type_t const type,
		    ::std::string const & name,
		    ::std::string const & what,
		    char const * const base_file_name,
		    char const * const file_name,
		    int const line);
    /**
     * @brief Implementation of @ref Logging_Config::register_logger
     *
     * Specs are identical. -- mutexing is handled in the surrounding context
     */
    inline void register_logger(Logger * const logger);

    /**
     * @brief Implementation of @ref Logging_Config::register_logger
     *
     * Specs are identical. -- mutexing is handled in the surrounding context
     */
    inline void unregister_logger(Logger * const logger);

    /* @} */
private:
    typedef ::std::vector<Logger *> Loggers_t;
    /*
     * @brief the registered loggers.
     */
    Loggers_t m_loggers;

#if DIAGNOSTICS_USE_ACE == 1
    /*
     * @brief process id of the process
     */
    Pid_t m_pid;
    static int const m_hostname_max_len=500;
    /*
     * @brief hostname where the process is running
     */
    char m_hostname[m_hostname_max_len];
    /*
     * @brief time when the singleton is constructed
     */
    ACE_Time_Value m_startup_time;
#endif
};

////////////////////////////////////////////////////////////////////////////////

Logging_Facility_Internal::Logging_Facility_Internal()
    throw()
#if DIAGNOSTICS_USE_ACE == 1
    : m_pid(ACE_OS::getpid()),
      m_startup_time(ACE_OS::gettimeofday())
#endif
{
#if DIAGNOSTICS_USE_ACE == 1
    if(ACE_OS::hostname(m_hostname,m_hostname_max_len)) {
	DIAGNOSTICS_PANIC_LOG("Error getting hostname -- aborting","");
	abort();
    }
#endif

    // setting the initial loggers
    try {
	Logging_Config::set_initial_logger(m_loggers);
    }
    catch(...){
	DIAGNOSTICS_PANIC_LOG("Unexpected Exception while calling set_initial_logger -- aborting","");
	::std::abort();
    }

    // sending initial message
    ::std::ostringstream what;
#if DIAGNOSTICS_USE_ACE == 1
    what << "diagnostics startup time " << m_startup_time.sec() << "-" << m_startup_time.usec();
#endif
    try {
	log(level_prod,type_log_open,"Starting Logging Framework",what.str(),"","",1);
    }
    catch(...){
	DIAGNOSTICS_PANIC_LOG("Unexpected Exception while sending log_open -- aborting","");
	::std::abort();
    }
}

Logging_Facility_Internal::~Logging_Facility_Internal()
    throw()
{
    // sending final message
    try {
	log(level_prod,type_log_close,"Stopping Logging Framework","","","",1);
    }
    catch(...){
	DIAGNOSTICS_PANIC_LOG("Unexpected Exception while sending log_close","");
    }

    // closing loggers
    Loggers_t::const_iterator current(m_loggers.begin());
    Loggers_t::const_iterator const end(m_loggers.end());
    for(;current!=end;++current) {
	try {
	    (*current)->close();
	}
	catch(...){
	    DIAGNOSTICS_PANIC_LOG("Unexpected Exception while closing logger","");
	}
    }

    // unregistering them all
    m_loggers.resize(0);
}

////////////////////////////////////////////////////////////////////////////////

Logging_Facility_Internal* Logging_Facility_Internal::m_instance=NULL;

Logging_Facility_Internal* Logging_Facility_Internal::instance()
{
    if(m_instance!=NULL) return m_instance;
    // registering for deletion at exit -- not clean
    ::std::atexit(&Logging_Facility_Internal::atexit_handler);
    return m_instance=new Self;
}

void Logging_Facility_Internal::atexit_handler()
{
    delete Logging_Facility_Internal::m_instance;
}


////////////////////////////////////////////////////////////////////////////////

#if DIAGNOSTICS_USE_ACE == 1
#  define DIAGNOSTICS_RECORD(level,type,name,what,base_file_name,file_name,line) \
    ACE_Time_Value time(ACE_OS::gettimeofday()); \
    Record record(level,type,name,what,base_file_name,file_name,line, \
		  m_pid,ACE_OS::thr_self(),time.sec(),time.usec(),m_hostname)
#else 
#  define DIAGNOSTICS_RECORD(level,type,name,what,base_file_name,file_name,line) \
    Record record(level,type,name,what,base_file_name,file_name,line)
#endif






////////////////////////////////////////////////////////////////////////////////

void Logging_Facility_Internal::log(Level_t const level,
				    Type_t const type,
				    ::std::string const & name,
				    ::std::string const & what,
				    char const * const base_file_name,
				    char const * const file_name,
				    int const line)
{
    DIAGNOSTICS_RECORD(level,type,name,what,base_file_name,file_name,line);

    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    // should not throw but might throw... handled in Logging_Facility::log
    for(;current!=end;++current) (*current)->log(record);
}

void Logging_Facility_Internal::register_logger(Logger * const logger) 
{
    if(logger==NULL) throw Logging_Config_Exception("logger==NULL");

    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    for(;current!=end;++current) {
	if(*current==logger) throw Logging_Config_Exception("logger already registered");
    }
    // sending initial message
    ::std::ostringstream what;
#if DIAGNOSTICS_USE_ACE == 1
    what << "diagnostics startup time " << m_startup_time.sec() << "-" << m_startup_time.usec();
#endif
    DIAGNOSTICS_RECORD(level_prod,type_log_open,"Starting Logger",what.str(),"","",0);

    // if the logger throws for whatever reason, it is not registered.
    logger->log(record);

    m_loggers.push_back(logger);
}


void Logging_Facility_Internal::unregister_logger(Logger * const logger) 
{
    if(logger==NULL) throw Logging_Config_Exception("logger==NULL");

    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    for(;current!=end;++current) {
	if(*current==logger) {
	    m_loggers.erase(current);
	    // logger is unregistered -- afterwards it might throw...
	    DIAGNOSTICS_RECORD(level_prod,type_log_close,"Stopping Logger","","","",0);
	    logger->log(record);
	    return;
	}
    }
    throw Logging_Config_Exception("logger already not registered");
}

INTERNAL_NAMESPACE_END;

////////////////////////////////////////////////////////////////////////////////
//
// The mutexing
//
///////////////////////////////////////////////////////////////////////////////

#if DIAGNOSTICS_USE_ACE == 1
INTERNAL_NAMESPACE_BEGIN;
/**
 * @brief Simple Lock Guard with a method to check for nesting.
 *
 * If @ref DIAGNOSTICS_CHECK_FOR_NESTING != 1 @ref nesting always
 * returns false -- and a non recursive mutex is used. The @ref
 * m_mutex is created on the heap to allow usage even during static
 * initialization.
 *
 * @todo Check for mutex mess-ups.
 */
class Lock_Guard
{
private:
#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
    typedef ACE_Recursive_Thread_Mutex Mutex_t;
#  else
    typedef ACE_Thread_Mutex Mutex_t;
#endif

    static Mutex_t *m_mutex;
    
public:
    Lock_Guard() 
    {
	if(m_mutex==NULL) m_mutex=new Mutex_t();
	m_mutex->acquire();
    }
    ~Lock_Guard()
    {
	m_mutex->release();
    }

#  if DIAGNOSTICS_CHECK_FOR_NESTING == 1
    inline bool nesting() 
    {
	return m_mutex->get_nesting_level()!=1;
    }
#  else
    inline bool nesting() 
    {
	return false;
    }
#  endif    
};

Lock_Guard::Mutex_t* Lock_Guard::m_mutex=NULL;
INTERNAL_NAMESPACE_END;

/**
 * @brief acquires logging framework mutex -- and writes to the panic log
 * if nesting occurs. 
 *
 * @todo throw if the mutex is messed up
 */
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(WHAT) \
    INTERNAL_NAMESPACE::Lock_Guard lock_guard; \
    if(lock_guard.nesting()) { \
        DIAGNOSTICS_PANIC_LOG("Nested Locking in ",WHAT); \
        return; \
    }

/**
 * @brief acquires logging framework mutex -- and throws if nesting occurs. 
 *
 * @todo throw if the mutex is messed up
 */
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD1(WHAT) \
    INTERNAL_NAMESPACE::Lock_Guard lock_guard; \
    if(lock_guard.nesting()) { \
        throw Logging_Config_Exception("Nested Locking in " WHAT); \
        return; \
    }
#else 
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD ((void)0)
#  define DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD1 ((void)0)
#endif

////////////////////////////////////////////////////////////////////////////////
//
// Logging_Facility
//
////////////////////////////////////////////////////////////////////////////////

void Logging_Facility::panic_log(::std::string const & name,
				 ::std::string const & what,
				 char const * const base_file_name,
				 char const * const file_name,
				 int const line) 
{
    // if this does not work -- we're done.
    ::std::cerr << "PANIC LOG: " 
		<< name << " " 
		<< what << " [ " 
		<< base_file_name << " "
		<< file_name << " "
		<< line << " ]" 
		<< ::std::endl;
}

void Logging_Facility::log(Level_t const level,
			   Type_t const type,
			   ::std::string const & name,
			   ::std::string const & what,
			   char const * const base_file_name,
			   char const * const file_name,
			   int const line) 
    throw()
    try
{
    // writes to panic log if nesting occurs
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD(("Logging_Facility::log(" +
					     ::std::string(level_to_string(level)) + ","
					     + type_to_string(type) + ","
					     + name + ","
					     + what + ","
					     + base_file_name + ","
					     + file_name + ")"));

    // aborts if instance fails (precisely, the internal cstr)
    // should not throw at all -- since the loggers should not throw. 
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->log
	(level,type,name,what,base_file_name,file_name,line);
}
catch(...)
{
    // if something goes wrong, i.e. a logger throwed, out of memory, we still try...
    DIAGNOSTICS_PANIC_LOG("Unexpected exception in Logging_Facility::log(",
			  (::std::string(level_to_string(level)) + ","
			   + type_to_string(type) + ","
			   + name + ","
			   + what + ","
			   + base_file_name + ","
			   + file_name + ")")); 
}



////////////////////////////////////////////////////////////////////////////////
//
// Logging_Config
//
////////////////////////////////////////////////////////////////////////////////

void Logging_Config::register_logger(Logger * const logger)
    throw(Logging_Config_Exception)
{
    // Throws if nesting occurs
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD1("in Logging_Config::register_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is not registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->register_logger(logger);
}



void Logging_Config::unregister_logger(Logger * const logger)
    throw(Logging_Config_Exception)
{
    // Throws if nesting occurs.
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD1("in Logging_Config::unregister_logger");

    // Aborts if instance fails (precisely, the internal cstr).
    // Throws Logging_Config_Exception if the logger is not registered.
    // If the logger throws, the exception is going through and is, indeed, unexpected. 
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance()->unregister_logger(logger);
}


void Logging_Config::init()
    throw(Logging_Config_Exception)
{
    // Throws if nesting occurs.
    DIAGNOSTICS_LOGGING_FACILITY_LOCK_GUARD1("in Logging_Config::init");

    // Aborts if instance fails (precisely, the internal cstr).
    INTERNAL_NAMESPACE::Logging_Facility_Internal::instance();
}


DIAGNOSTICS_NAMESPACE_END;
