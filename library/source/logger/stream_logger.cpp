
#include <diagnostics/logger/stream_logger.hpp>

DIAGNOSTICS_NAMESPACE_BEGIN;

Stream_Logger::Stream_Logger(::std::ostream & stream) 
    throw() :
    p_stream(stream)
{
}

void Stream_Logger::log(Record const & record)
    throw()
{
    static char const * const level_map[]= {"PRO ","DEB ","AUD ","TES ","UNK "};
    
    Level_t const level(record.level());
    char const * const level_str(level>level_test ? level_map[level_test+1] : level_map[level]);

    static char const * const type_map[]= 
	{ "block_enter ",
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
	  "testcase_exit ",
 
          "unknown "};

    Type_t const type(record.type());
    char const * const type_str(type>type_testcase_exit ? level_map[type_testcase_exit+1] : type_map[type]);
    
    
    p_stream << level_str  
	     << type_str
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
	     << ::std::endl;
    

}


DIAGNOSTICS_NAMESPACE_END;
