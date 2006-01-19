include $(top_srcdir)/diagnostics.am

TESTS = level logging_config logging_facility record type
check_PROGRAMS = level logging_config logging_facility record type
level_SOURCES = level.t.cpp
logging_config_SOURCES = logging_config.t.cpp
logging_facility_SOURCES = logging_facility.t.cpp
record_SOURCES = record.t.cpp
type_SOURCES = type.t.cpp
TESTS_ENVIRONMENT = LD_LIBRARY_PATH=@DIAGNOSTICSDIR@/bin/lib

noinst_LTLIBRARIES = libframe.la
libframe_la_SOURCES = \
exception.cpp \
exception.hpp \
level.hpp \
logger.cpp \
logger.hpp \
logging_config.cpp \
logging_config_exception.cpp \
logging_config_exception.hpp \
logging_config.hpp \
logging_facility.cpp \
logging_facility.hpp \
logging_implementation.cpp \
logging_implementation.hpp \
logging_mutex.cpp \
logging_mutex.hpp \
namespace.hpp \
platform_config.hpp \
platform.hpp \
pp_config.hpp \
record.cpp \
record.hpp \
set_initial_loggers.hpp \
std_exception.cpp \
std_exception.hpp \
type.hpp \
version.cpp \
version.hpp

pkginclude_framedir = $(pkgincludedir)/frame
pkginclude_frame_HEADERS = \
exception.hpp \
level.hpp \
logger.hpp \
logging_config_exception.hpp \
logging_config.hpp \
logging_facility.hpp \
logging_implementation.hpp \
logging_mutex.hpp \
namespace.hpp \
platform_config.hpp \
platform.hpp \
pp_config.hpp \
record.hpp \
set_initial_loggers.hpp \
std_exception.hpp \
type.hpp \
version.hpp

