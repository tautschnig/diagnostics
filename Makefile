
################################################################################
#
# BUILD ENVIRONMENT CONFIGURATION
#
################################################################################

ENV_LIB_ROOT=../../env

include $(ENV_LIB_ROOT)/makefiles/framework/Makefile.preludium

################################################################################
#
# BUILD MANAGEMENT
#
################################################################################

# BUILD_PATH=$(ENV_LIB_ROOT)/../build
# BUILD_SOURCE=stable
# BUILD_TARGET=exp

################################################################################
#
# PROJECT MANAGEMENT
#
################################################################################

LIB_NAME=diagnostics
PROJECT_NAME=diagnostics
PROJECT_INTERFACE_ROOT=diagnostics

################################################################################
#
# EXTERNAL SOURCES
#
################################################################################

# libs which are third party provided
# LIB_PATH=
# LIBS=
CONFIG_EXTERNAL_LIBS=ace-dynamic

# libs which are built by ourselves 
# CONFIG_OWN_LIBS=

################################################################################
#
# MAKEFILE MODUELS
#
################################################################################

CONFIG_MODULES=cc link doxy emacstags listing sizes cvs

DOXY_MACRO_PREDEFINED=DEBUG__LEVEL__=2  #DIAGNOSTICS_USE_ACE=1

################################################################################
#
# INTENRAL SOURCE
#
################################################################################

# DOC_DIR=doc

# LIB_INTERFACE_DIR=library/interface
# LIB_SOURCE_DIR=library/source

# EXEC_DIR=executables

# DEPS_DIR=.deps

# DOXY_TAG_FILES=

################################################################################
#
# BUILD ENVIRONMENT LOADING
#
################################################################################

include $(ENV_LIB_ROOT)/makefiles/framework/Makefile.postludium

################################################################################
#
# Unittesting
#
################################################################################

.PHONY: rega regd regb reg

rega: $(addprefix $(audit_dir_t)/,$(cc_lib_t_cpp_with_path:.cpp=)) \
      $(addprefix $(audit_dir_t)/,$(cc_lib_interface_t_cpp_with_path:.cpp=)) 
	for i in $? ; do command $$i run "/*" ; done

regd: $(addprefix $(debug_dir_t)/,$(cc_lib_t_cpp_with_path:.cpp=)) \
      $(addprefix $(debug_dir_t)/,$(cc_lib_interface_t_cpp_with_path:.cpp=)) 
	for i in $? ; do command $$i run "/*" ; done

regb: $(addprefix $(binary_dir_t)/,$(cc_lib_t_cpp_with_path:.cpp=)) \
      $(addprefix $(binary_dir_t)/,$(cc_lib_interface_t_cpp_with_path:.cpp=)) 
	for i in $? ; do command $$i run "/*" ; done

reg: rega regd regb

# Local Variables:
# mode:makefile
# End:
