
#include <diagnostics/namespace.hpp>
#include <diagnostics/logger.hpp>
#include <diagnostics/record.hpp>
#include <diagnostics/logging_facility.hpp>
#include <diagnostics/stream_logger.hpp>

#include <iostream>

DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Facility::set_Initial_Logger(::std::vector<Logger *> & loggers)
    throw()
{
}
DIAGNOSTICS_NAMESPACE_END;


using namespace DIAGNOSTICS_NAMESPACE;

int main()
{
    Logging_Facility::init();
    
    Logging_Facility::register_Logger(new Stream_Logger(cout));

    Logging_Facility::log(Record::production,Record::block_enter,"NAME","WHAT","INC","FILE",1);
    
    return 0;
}
