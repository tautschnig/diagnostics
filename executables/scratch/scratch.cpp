/*
 * Diagnostics - A Framework for Program Monitoring and Diagnostics
 * Copyright (C) 2002-2005 Christian Schallhart
 *
 * For permission to use, modify, copy, or distribute this software,
 * contact the author (christian@schallhart.net). 
 */

#include <diagnostics/macros/front_end.hpp>
#include <diagnostics/configuration.hpp>
#include <diagnostics/logger/file_logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
    loggers.push_back(new File_Logger("test/diagnostic.log"));
}
DIAGNOSTICS_NAMESPACE_END;

namespace x
{
    

    struct bla
    {
	static void x()
	{
	    DIAGNOSTICS_AUDIT_METHOD_ENTER("");
	    DIAGNOSTICS_AUDIT_METHOD_EXIT;
	}
	
    };
    
}

int main()
{
    DIAGNOSTICS_AUDIT_PROCEDURE_ENTER("");

    ::x::bla::x();
    
    return 0;
    DIAGNOSTICS_AUDIT_PROCEDURE_EXIT;
}

// vim:ts=4:sw=4
