USE_DAISYSP_LGPL=1
# Project Name
TARGET = dub_siren

# Sources
CPP_SOURCES = \
dub_siren.cpp \
lr_filter.cpp 


# Library Locations
LIBDAISY_DIR = ../../libDaisy/
DAISYSP_DIR = ../../DaisySP/

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

LDFLAGS += -u _printf_float

