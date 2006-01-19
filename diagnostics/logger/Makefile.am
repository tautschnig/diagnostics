include $(top_srcdir)/diagnostics.am

TESTS = file_logger.t stream_logger.t
check_PROGRAMS = file_logger.t stream_logger.t
file_logger_t_SOURCES = file_logger.t.cpp
file_logger_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics.la
stream_logger_t_SOURCES = stream_logger.t.cpp
stream_logger_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics.la

#check-local:
#	mkdir -p $(top_srcdir)/test
#	check_path=`pwd` ; cd $(top_srcdir) ; \
#		$$check_path/stream_logger.t run "/*" 2

noinst_LTLIBRARIES = liblogger.la
liblogger_la_SOURCES = \
file_logger.cpp \
file_logger.hpp \
intending_file_logger.cpp \
intending_file_logger.hpp \
intending_stream_logger.cpp \
intending_stream_logger.hpp \
stream_logger.cpp \
stream_logger.hpp

pkginclude_loggerdir = $(pkgincludedir)/logger
pkginclude_logger_HEADERS = \
file_logger.hpp \
intending_file_logger.hpp \
intending_stream_logger.hpp \
stream_logger.hpp

