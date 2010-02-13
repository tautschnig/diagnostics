# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = liblogger.la
liblogger_la_SOURCES = file_logger.cpp intending_file_logger.cpp intending_stream_logger.cpp stream_logger.cpp 
pkginclude_HEADERS = file_logger.hpp intending_file_logger.hpp intending_stream_logger.hpp stream_logger.hpp 
check_PROGRAMS = file_logger stream_logger 
file_logger_SOURCES = file_logger.t.cpp
# add additional objects required to build file_logger here, like 
# file_logger_LDADD = ../base/libbase.la libbla.la
file_logger_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

stream_logger_SOURCES = stream_logger.t.cpp
# add additional objects required to build stream_logger here, like 
# stream_logger_LDADD = ../base/libbase.la libbla.la
stream_logger_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la ../util/libutil_ts.la

include_diagnostics_loggerdir = $(includedir)/diagnostics/logger
include_diagnostics_logger_HEADERS = file_logger.hpp intending_file_logger.hpp intending_stream_logger.hpp stream_logger.hpp 
TESTS = file_logger stream_logger 
