include $(top_srcdir)/diagnostics.am

TESTS = level.t logging_config.t logging_facility.t record.t type.t
check_PROGRAMS = level.t logging_config.t logging_facility.t record.t type.t
level_t_SOURCES = level.t.cpp
level_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
logging_config_t_SOURCES = logging_config.t.cpp
logging_config_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
logging_facility_t_SOURCES = logging_facility.t.cpp
logging_facility_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
record_t_SOURCES = record.t.cpp
record_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la
type_t_SOURCES = type.t.cpp
type_t_LDADD = $(top_srcdir)/diagnostics/libdiagnostics_ts.la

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

