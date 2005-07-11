/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

/**
 * @file diagnostics/frame/platform.hpp
 *
 * $Id: platform.hpp,v 1.8 2005/06/23 09:54:29 esdentem Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: beta] Contains the class @ref diagnostics::Platform
 * which wraps all system calls (with the execption of the muetexing
 * logging_mutex.hpp).
 *
 * @test none
 */

#ifndef DIAGNOSTICS__FRAME__PLATFORM_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__PLATFORM_HPP__INCLUDE_GUARD

#include <diagnostics/frame/platform_config.hpp>

#if DIAGNOSTICS_INTERNAL_SWITCH_USE_ACE == 1

#  include <ace/OS.h> // for pid_t and ACE_thread_t

DIAGNOSTICS_NAMESPACE_BEGIN;
typedef pid_t Pid_t;
typedef ACE_thread_t Tid_t;
typedef long Sec_t;
typedef long Usec_t;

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

#endif

#endif
// vim:ts=4:sw=4
