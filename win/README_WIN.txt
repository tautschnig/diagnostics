Visual Studio Project Files
===========================

* Quick Setup: *
1. Load the project file with Visual Studio 2005 and compile a profile of your choice. There are currently four profiles available, resembling the different methods of code generation for static libraries
2. Link to the new library in the win/lib directory


* Issues when compiling under Windows *
 - The compiler flag /ZI (Program Database Edit and Continue) will break the __LINE__ preprocessor macro and should be avoided
 - Since the debugging database is not copied to the win/lib directory automatically, debug information is not available when linking to diagnostics; If you intend to debug diagnostics directly in such a case, remember you'll have to copy the debug database files manually


* Known bugs *
 - The __BASE_FILE__ preprocessor macro is not available under Win32! It's currently replaced by an empty string. If you require __BASE_FILE__ you can manually define it in your cpp-files (before including any diagnostics headers) as a workaround




* Windows specific TODOs: *
  -- win32 implementation of load_symbol() (extensions/instrumentation/load_symbol.cpp)