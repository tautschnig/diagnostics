# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = libtest_system.la
libtest_system_la_SOURCES = current_test_logger.cpp file_test_data_source.cpp filter_test_data.cpp interactive_test_data_adaptor.cpp list_test_suite_traversal.cpp mutexed_test_data.cpp run_test_suite_traversal.cpp stream_test_data_adaptor.cpp stream_test_system.cpp test_data_adaptor.cpp test_data_source.cpp test_list_result.cpp test_logger.cpp test_run_result.cpp test_suite_traversal.cpp test_system.cpp 
pkginclude_HEADERS = current_test_logger.hpp file_test_data_source.hpp filter_test_data.hpp interactive_test_data_adaptor.hpp list_test_suite_traversal.hpp mutexed_test_data.hpp run_test_suite_traversal.hpp stream_test_data_adaptor.hpp stream_test_system.hpp test_data_adaptor.hpp test_data_adaptor.ts.hpp test_data_source.hpp test_data_source.ts.hpp test_list_result.hpp test_logger.hpp test_run_result.hpp test_suite_traversal.hpp test_system.hpp 
check_PROGRAMS = file_test_data_source filter_test_data list_test_suite_traversal stream_test_data_adaptor stream_test_system test_list_result test_logger test_run_result test_suite_traversal 
file_test_data_source_SOURCES = file_test_data_source.t.cpp
# add additional objects required to build file_test_data_source here, like 
# file_test_data_source_LDADD = ../base/libbase.la libbla.la
file_test_data_source_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

filter_test_data_SOURCES = filter_test_data.t.cpp
# add additional objects required to build filter_test_data here, like 
# filter_test_data_LDADD = ../base/libbase.la libbla.la
filter_test_data_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

list_test_suite_traversal_SOURCES = list_test_suite_traversal.t.cpp
# add additional objects required to build list_test_suite_traversal here, like 
# list_test_suite_traversal_LDADD = ../base/libbase.la libbla.la
list_test_suite_traversal_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

stream_test_data_adaptor_SOURCES = stream_test_data_adaptor.t.cpp
# add additional objects required to build stream_test_data_adaptor here, like 
# stream_test_data_adaptor_LDADD = ../base/libbase.la libbla.la
stream_test_data_adaptor_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

stream_test_system_SOURCES = stream_test_system.t.cpp
# add additional objects required to build stream_test_system here, like 
# stream_test_system_LDADD = ../base/libbase.la libbla.la
stream_test_system_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

test_list_result_SOURCES = test_list_result.t.cpp
# add additional objects required to build test_list_result here, like 
# test_list_result_LDADD = ../base/libbase.la libbla.la
test_list_result_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

test_logger_SOURCES = test_logger.t.cpp
# add additional objects required to build test_logger here, like 
# test_logger_LDADD = ../base/libbase.la libbla.la
test_logger_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

test_run_result_SOURCES = test_run_result.t.cpp
# add additional objects required to build test_run_result here, like 
# test_run_result_LDADD = ../base/libbase.la libbla.la
test_run_result_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

test_suite_traversal_SOURCES = test_suite_traversal.t.cpp
# add additional objects required to build test_suite_traversal here, like 
# test_suite_traversal_LDADD = ../base/libbase.la libbla.la
test_suite_traversal_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la libtest_system_ts.la ../../util/libutil_ts.la

include_diagnostics_unittest_test_systemdir = $(includedir)/diagnostics/unittest/test_system
include_diagnostics_unittest_test_system_HEADERS = current_test_logger.hpp file_test_data_source.hpp filter_test_data.hpp interactive_test_data_adaptor.hpp list_test_suite_traversal.hpp mutexed_test_data.hpp run_test_suite_traversal.hpp stream_test_data_adaptor.hpp stream_test_system.hpp test_data_adaptor.hpp test_data_source.hpp test_list_result.hpp test_logger.hpp test_run_result.hpp test_suite_traversal.hpp test_system.hpp 

noinst_LTLIBRARIES += libtest_system_ts.la
libtest_system_ts_la_SOURCES = test_data_adaptor.ts.cpp test_data_source.ts.cpp

TESTS = file_test_data_source filter_test_data list_test_suite_traversal stream_test_data_adaptor stream_test_system test_list_result test_logger test_run_result test_suite_traversal 
