
#include <diagnostics/stream_logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Stream_Logger::Stream_Logger(::std::ostream & stream) 
    throw() :
    p_stream(stream)
{
}

void Stream_Logger::log(Record const & record)
    throw()
{
    static char * level_map[]= {"PROD ","DEB ","AUD ","TEST "};
    

    static char * type_map[]= { "block_enter ",
				"block_exit ",
				
				"procedure_enter ",
				"procedure_exit ",
				
				"method_enter ",
				"method_exit ",
				
				"trace ",
				"trace_binary ",
				
				"failed_assertion ",
				
				"unexpected_exception ",
				"wrong_exception ",

				"testcase_enter ",
				"testcase_exit " };
    
    
    p_stream << level_map[record.level()] 
	     << type_map[record.type()]
	     << record.name() << " " 
	     << record.what() << " ["
	     << record.base_File_Name() << " "
	     << record.file_Name() << " "
	     << record.line() << "] "
#if DIAGNOSTICS_USE_ACE == 1
	     << record.pid() << "/" 
	     << record.tid() << "/"
	     << record.sec() << "-"
	     << record.usec() << " " 
	     << record.hostname()
#endif
	     << endl;
    

}


DIAGNOSTICS_NAMESPACE_END;
