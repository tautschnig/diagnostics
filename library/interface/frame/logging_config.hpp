
#ifndef DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__FRAME__LOGGING_CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/frame/config.hpp>
#include <diagnostics/frame/logger.hpp>
#include <diagnostics/frame/record.hpp>

#include <vector>

DIAGNOSTICS_NAMESPACE_BEGIN;

class Logging_Config
{
public:
    static void register_Logger(Logger * const logger) 
	throw();
    static void unregister_Logger(Logger * const logger) 
	throw();

    static void init()
	throw();

    static void set_Initial_Logger(::std::vector<Logger *> & loggers)
	throw();
};

DIAGNOSTICS_NAMESPACE_END;

#endif
