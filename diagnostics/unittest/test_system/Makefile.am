include $(top_srcdir)/diagnostics.am

TESTS = \
file_test_data_source.t \
filter_test_data.t \
list_test_suite_traversal.t \
stream_test_data_adaptor.t \
stream_test_system.t \
test_list_result.t \
test_logger.t \
test_run_result.t \
test_suite_traversal.t

check_PROGRAMS = \
file_test_data_source.t \
filter_test_data.t \
list_test_suite_traversal.t \
stream_test_data_adaptor.t \
stream_test_system.t \
test_list_result.t \
test_logger.t \
test_run_result.t \
test_suite_traversal.t

file_test_data_source_t_SOURCES = file_test_data_source.t.cpp
file_test_data_source_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
filter_test_data_t_SOURCES = filter_test_data.t.cpp
filter_test_data_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
list_test_suite_traversal_t_SOURCES = list_test_suite_traversal.t.cpp
list_test_suite_traversal_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
stream_test_data_adaptor_t_SOURCES = stream_test_data_adaptor.t.cpp
stream_test_data_adaptor_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
stream_test_system_t_SOURCES = stream_test_system.t.cpp
stream_test_system_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
test_list_result_t_SOURCES = test_list_result.t.cpp
test_list_result_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
test_logger_t_SOURCES = test_logger.t.cpp
test_logger_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
test_run_result_t_SOURCES = test_run_result.t.cpp
test_run_result_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
test_suite_traversal_t_SOURCES = test_suite_traversal.t.cpp
test_suite_traversal_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la

noinst_LTLIBRARIES = libtest_system_ts.la
libtest_system_ts_la_SOURCES = \
test_data_adaptor.ts.cpp \
test_data_source.ts.cpp

noinst_LTLIBRARIES += libtest_system.la
libtest_system_la_SOURCES = \
current_test_logger.cpp \
current_test_logger.hpp \
file_test_data_source.cpp \
file_test_data_source.hpp \
filter_test_data.cpp \
filter_test_data.hpp \
interactive_test_data_adaptor.cpp \
interactive_test_data_adaptor.hpp \
list_test_suite_traversal.cpp \
list_test_suite_traversal.hpp \
mutexed_test_data.cpp \
mutexed_test_data.hpp \
run_test_suite_traversal.cpp \
run_test_suite_traversal.hpp \
stream_test_data_adaptor.cpp \
stream_test_data_adaptor.hpp \
stream_test_system.cpp \
stream_test_system.hpp \
test_data_adaptor.cpp \
test_data_adaptor.hpp \
test_data_source.cpp \
test_data_source.hpp \
test_list_result.cpp \
test_list_result.hpp \
test_logger.cpp \
test_logger.hpp \
test_run_result.cpp \
test_run_result.hpp \
test_suite_traversal.cpp \
test_suite_traversal.hpp \
test_system.cpp \
test_system.hpp

pkginclude_unittest_test_systemdir = $(pkgincludedir)/unittest/test_system
pkginclude_unittest_test_system_HEADERS = \
current_test_logger.hpp \
file_test_data_source.hpp \
filter_test_data.hpp \
interactive_test_data_adaptor.hpp \
list_test_suite_traversal.hpp \
mutexed_test_data.hpp \
run_test_suite_traversal.hpp \
stream_test_data_adaptor.hpp \
stream_test_system.hpp \
test_data_adaptor.hpp \
test_data_source.hpp \
test_list_result.hpp \
test_logger.hpp \
test_run_result.hpp \
test_suite_traversal.hpp \
test_system.hpp
