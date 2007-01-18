# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = libmemory.la
libmemory_la_SOURCES = allocation_database.cpp annotations.cpp 
pkginclude_HEADERS = allocation_database.hpp allocation_record.hpp annotations.hpp malloc_allocator.hpp names.hpp namespace.hpp operators.hpp tick.hpp 
include_diagnostics_extensions_memorydir = $(includedir)/diagnostics/extensions/memory
include_diagnostics_extensions_memory_HEADERS = allocation_database.hpp allocation_record.hpp annotations.hpp malloc_allocator.hpp names.hpp namespace.hpp operators.hpp tick.hpp

noinst_LTLIBRARIES += libdummy_ts.la
libdummy_ts_la_SOURCES = dummy.ts.cpp

