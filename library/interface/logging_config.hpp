
#ifndef DIAGNOSTICS__LOGGING_CONFIG_HPP__INCLUDE_GUARD
#define DIAGNOSTICS__LOGGING_CONFIG_HPP__INCLUDE_GUARD

#include <diagnostics/config.hpp>
#include <diagnostics/logger.hpp>
#include <diagnostics/record.hpp>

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
