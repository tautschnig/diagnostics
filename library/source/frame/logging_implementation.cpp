/**
 * @file "library/source/frame/logging_implementation.cpp"
 *
 * $Id: logging_implementation.cpp,v 1.1 2003/04/23 20:58:25 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Implementation of @ref Logging_Implementation
 */

#include "library/source/frame/logging_implementation.hpp"

#include <diagnostics/frame/logging_config.hpp>

#include <cstdlib> // for atexit

#include <sstream>

#if DIAGNOSTICS_USE_ACE == 1
#  include <ace/Synch.h>
#endif

#include <vector>
#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
INTERNAL_NAMESPACE_BEGIN;


Logging_Implementation::Logging_Implementation()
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
	log(LEVEL_PROD,TYPE_LOG_OPEN,"Starting Logging Framework",what.str(),"","",1);
    }
    catch(...){
	DIAGNOSTICS_PANIC_LOG("Unexpected Exception while sending log_open -- aborting","");
	::std::abort();
    }
}

Logging_Implementation::~Logging_Implementation()
{
    // sending final message
    try {
	log(LEVEL_PROD,TYPE_LOG_CLOSE,"Stopping Logging Framework","","","",1);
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

Logging_Implementation* Logging_Implementation::m_instance=NULL;

Logging_Implementation* Logging_Implementation::setup_instance()
{
    // registering for deletion at exit -- not clean
    ::std::atexit(&Logging_Implementation::atexit_handler);
    return m_instance=new Self;
}

void Logging_Implementation::atexit_handler()
{
    delete Logging_Implementation::m_instance;
}


////////////////////////////////////////////////////////////////////////////////

void Logging_Implementation::register_logger(Logger * const logger) 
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
    DIAGNOSTICS_RECORD(LEVEL_PROD,TYPE_LOG_OPEN,"Starting Logger",what.str(),"","",0);

    // if the logger throws for whatever reason, it is not registered.
    logger->log(record);

    m_loggers.push_back(logger);
}


void Logging_Implementation::unregister_logger(Logger * const logger) 
{
    if(logger==NULL) throw Logging_Config_Exception("logger==NULL");

    Loggers_t::iterator current(m_loggers.begin());
    Loggers_t::iterator const end(m_loggers.end());

    for(;current!=end;++current) {
	if(*current==logger) {
	    m_loggers.erase(current);
	    // logger is unregistered -- afterwards it might throw...
	    DIAGNOSTICS_RECORD(LEVEL_PROD,TYPE_LOG_CLOSE,"Stopping Logger","","","",0);
	    logger->log(record);
	    return;
	}
    }
    throw Logging_Config_Exception("logger already not registered");
}

INTERNAL_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;
