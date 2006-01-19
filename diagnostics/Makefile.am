include $(top_srcdir)/diagnostics.am

SUBDIRS = \
extensions \
logger \
unittest \
macros \
frame \
util

lib_LTLIBRARIES = libdiagnostics.la
libdiagnostics_la_SOURCES = 
libdiagnostics_la_LIBADD = \
extensions/instrumentation/libinstrumentation.la \
extensions/memory/libmemory.la \
frame/libframe.la \
logger/liblogger.la \
unittest/libunittest.la \
unittest/test_system/libtest_system.la \
util/libutil.la
														
libdiagnostics_la_LDFLAGS = -no-undefined -version-info 0:0:0 \
	-lACE -ldl -lpthread -lrt

noinst_LTLIBRARIES = libdiagnostics_ts.la
libdiagnostics_ts_la_SOURCES = 
libdiagnostics_ts_la_LIBADD = \
libdiagnostics.la \
unittest/test_system/libtest_system_ts.la \
util/libutil_ts.la
														
pkginclude_HEADERS = \
annotations.hpp \
configuration.hpp \
instrumentation.hpp \
lib_annotations.hpp \
memory.hpp \
unittest.hpp

