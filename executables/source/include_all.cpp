
#include <diagnostics/namespace.hpp>
#include <diagnostics/logger.hpp>
#include <diagnostics/record.hpp>
#include <diagnostics/logging_facility.hpp>
#include <diagnostics/logging_config.hpp>
#include <diagnostics/stream_logger.hpp>
#include <diagnostics/file_logger.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_Initial_Logger(::std::vector<Logger *> & loggers)
    throw()
{
}
DIAGNOSTICS_NAMESPACE_END;


using namespace DIAGNOSTICS_NAMESPACE;

int main()
{
    Logging_Config::init();
    
    Logging_Config::register_Logger(new Stream_Logger(cout));

    Logging_Facility::log(level_production,type_block_enter,"NAME","WHAT","INC","FILE",1);

    DIAGNOSTICS_LOGGING_FACILITY_LOG(level_production,type_block_enter,"NAME","WHAT");
    
    //Logging_Config::register_Logger(new File_Logger("bla"));

    DIAGNOSTICS_LOGGING_FACILITY_LOG(level_production,type_block_enter,"NAME","WHAT");

    return 0;
}
