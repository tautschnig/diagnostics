# This Makefile.am is maintained by config/update_makefiles, modifications may
# get lost. You need only change and maintain the "SUBDIRS =" line and possibly
# some LDADD for test cases, as directed by comments in case a test case is
# detected.
include $(top_srcdir)/model.am

# Add all desired subdirectories here, like
# SUBDIRS = dir1 dir2 dirX
SUBDIRS =

noinst_LTLIBRARIES = libutil.la
libutil_la_SOURCES = diff.cpp diff_generator.cpp marshaling.cpp diff_exception.cpp
pkginclude_HEADERS = assert_record.ts.hpp blind_test_run_result.ts.hpp compilation_mode.ts.hpp diff.hpp diff_generator.hpp dummy_logger.ts.hpp dummy_test_case.ts.hpp dummy_test_data.ts.hpp dummy_test_data_source.ts.hpp dummy_test_suite_traversal.ts.hpp dummy_values_for_tid_pid.ts.hpp dump_test_suite.ts.hpp from_string.hpp marshaling.hpp preprocessor.hpp record_vectors.ts.hpp test_suites.ts.hpp to_string.hpp diff_exception.hpp 
check_PROGRAMS = diff diff_generator 
diff_SOURCES = diff.t.cpp
# add additional objects required to build diff here, like 
# diff_LDADD = ../base/libbase.la libbla.la
diff_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la libutil_ts.la

diff_generator_SOURCES = diff_generator.t.cpp
# add additional objects required to build diff_generator here, like 
# diff_generator_LDADD = ../base/libbase.la libbla.la
diff_generator_LDADD = $(top_builddir)/diagnostics/libdiagnostics.la ../unittest/test_system/libtest_system_ts.la libutil_ts.la

include_diagnostics_utildir = $(includedir)/diagnostics/util
include_diagnostics_util_HEADERS = diff.hpp diff_exception.hpp diff_generator.hpp from_string.hpp marshaling.hpp preprocessor.hpp to_string.hpp 

noinst_LTLIBRARIES += libutil_ts.la
libutil_ts_la_SOURCES = blind_test_run_result.ts.cpp dummy_logger.ts.cpp dummy_test_case.ts.cpp dummy_test_data_source.ts.cpp dummy_test_data.ts.cpp dummy_test_suite_traversal.ts.cpp dump_test_suite.ts.cpp record_vectors.ts.cpp test_suites.ts.cpp

TESTS = diff diff_generator 
