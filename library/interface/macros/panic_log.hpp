/**
 * @file diagnostics/marcos/panic_log.hpp
 *
 * $Id: panic_log.hpp,v 1.2 2003/05/11 15:44:33 christian Exp $
 *
 * @author Christian Schallhart
 *
 * @brief [LEVEL: alpha] Macros for using the panic log
 */
#ifndef DIAGNOSTICS__MACROS__PANIC_LOG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__MACROS__PANIC_LOG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/namespace.hpp>
#include <diagnostics/frame/logging_facility.hpp>

#include <diagnostics/macros/config.hpp>

#define DIAGNOSTICS_PANIC_LOG(NAME,WHAT) \
::DIAGNOSTICS_NAMESPACE::Logging_Facility::panic_log( \
 NAME, \
 WHAT, \
DIAGNOSTICS_BASE_FILE, \
__FILE__, \
__LINE__)


#endif
