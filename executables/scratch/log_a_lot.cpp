#include <diagnostics/macros/front_end.hpp>
#include <diagnostics/configuration.hpp>
#include <diagnostics/logger/file_logger.hpp>

#include <iostream>



DIAGNOSTICS_NAMESPACE_BEGIN;
void set_initial_loggers(::std::vector<Logger *> & loggers)
{
    loggers.push_back(new File_Logger("test/scratch/a.lot"));
}
DIAGNOSTICS_NAMESPACE_END;


using namespace diagnostics;


int main()
    try 
{
    Logging_Config::init();

    for(int i=0;i<1024*1024;++i)
	DIAGNOSTICS_BASE_LOG(LEVEL_PROD,TYPE_TRACE,0,"xxx","YY");
    return 0;
}
catch(::diagnostics::Exception & e){
    ::std::cout << e.name() << ::std::endl
		<< e.what() << ::std::endl;
}

