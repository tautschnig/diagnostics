#include <diagnostics/annotations.hpp>
#include <diagnostics/configuration.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <iostream>



DIAGNOSTICS_NAMESPACE_BEGIN;
void Logging_Config::set_initial_logger(::std::vector<Logger *> & loggers)
{
    loggers.push_back(new File_Logger("a.lot"));
}
DIAGNOSTICS_NAMESPACE_END;


using namespace diagnostics;


int main()
    try 
{
    Logging_Config::init();

    for(int i=0;i<1024;++i)
	DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_TRACE,"xxx","YY");
    return 0;
}
catch(::diagnostics::Exception & e){
    ::std::cout << e.name() << ::std::endl
		<< e.what() << ::std::endl;
}

