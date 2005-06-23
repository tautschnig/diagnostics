/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file library/source/frame/platform.hpp
 *
 * $Id: platform.hpp,v 1.8 2005/06/23 09:54:29 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Contains the class @ref diagnostics::Platform
 * which wraps all system calls (with the execption of
 * logging_mutex.hpp and internal_code_guard.hpp).
 */

#ifndef DIAGNOSTICS__FRAME__PLATFORM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__PLATFORM_HPP__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

#if DIAGNOSTICS_SWITCH_SYSTEM_CALLS_ENABLED == 1

#  if DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1

DIAGNOSTICS_NAMESPACE_BEGIN;

struct Platform
{
    inline static Pid_t get_pid() { return ACE_OS::getpid(); }
    inline static ACE_thread_t get_tid() { return ACE_OS::thr_self(); }
    inline static int get_time(Sec_t & sec, Usec_t & usec)
    {
		ACE_Time_Value time(ACE_OS::gettimeofday());
		sec=time.sec();
		usec=time.usec();
		return 0;
    }
    inline static int get_hostname(char * const buffer, int const buffer_len)
    {
		return ACE_OS::hostname(buffer,buffer_len);
    }
    
};

DIAGNOSTICS_NAMESPACE_END;

#  endif

#endif

#endif
// vim:ts=4:sw=4
