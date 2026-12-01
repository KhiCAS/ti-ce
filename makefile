# ----------------------------------------
# Makefile Options for build configuration
# ----------------------------------------
#
# APPLANG=en (English, default)
# APPLANG=fr (French)
#
# VARIANT=normal (default)
# VARIANT=light (no spreadsheet, periodic table or approximate complex factorization)
# VARIANT=l2 is a compatibility alias for light

APPLANG ?= en
VARIANT ?= normal
BENCHMARK ?= NO

ifeq ($(filter $(BENCHMARK),YES NO),)
    $(error BENCHMARK must be YES or NO)
endif

FEATURE_DEFS = -DWITH_UNITS -DWITH_LAPLACE -DWITH_DESOLVE -DWITH_EQW -DWITH_PLOT -DWITH_TABVAR -DWITH_QUAD -DNO_MODFACTOR

ifeq ($(APPLANG),fr)
    LANG_DEF = -DFRANCAIS
else ifneq ($(APPLANG),en)
    $(error APPLANG must be either 'en' (default) or 'fr')
endif

ifneq ($(filter $(VARIANT),light l2),)
    FEATURE_DEFS += -DNO_APPROX_CFACTOR
else ifeq ($(VARIANT),normal)
    FEATURE_DEFS += -DWITH_PERIODIC -DWITH_SHEET -DWITH_STEPS -DASSISTANT
else
    $(error VARIANT must be either 'normal' (default), 'light' or 'l2')
endif

NAME = KhiCAS
COMPRESSED = NO
ARCHIVED = NO

CFLAGS = -Wall -Wextra -Oz -DMP_16BIT -DTICE -Isrc/tommath -Wno-unused-command-line-argument $(LANG_DEF)
CXXFLAGS = -std=c++14 -fno-rtti -Wall -Wextra -Oz -Iustl -Isrc/tommath -DMP_16BIT -DTICE -DHAVE_CONFIG_H -DXLIGHT -DCOMPILE_FOR_STABILITY \
    -Wno-unknown-pragmas -Wno-unneeded-internal-declaration -Wno-sign-compare -Wno-unused-function -Wno-unused-parameter \
    -Wno-unused-variable -Wno-unused-but-set-variable -Wno-deprecated-register -Wno-reorder-ctor -Wno-inline-new-delete \
    -Wno-deprecated-copy-with-user-provided-copy $(LANG_DEF) $(FEATURE_DEFS)

# Tune the whole-program optimization step for app size.
LTO_TUNING ?= AUTO
LTO_OUTLINE_MIN_BYTES ?= 11
LTO_INLINE_THRESHOLD ?= $(if $(LTO_TUNING_ENABLED),0,-10)
LTOFLAGS ?= $(CFLAGS) -Xclang -fmerge-functions -mllvm -inline-threshold=$(LTO_INLINE_THRESHOLD) $(LTO_BACKEND_FLAGS)
# Per-source experiments remain available, but the measured balanced policy
# preserves normal inlining heuristics. See readme.md for the measured tradeoff.
# Override with a space-separated list of source=threshold pairs, or clear it.
INLINE_THRESHOLDS ?=

CPP_EXTENSION = cc
DESCRIPTION =

APPLICATION = YES
APPLICATION_DESCRIPTION =

ALLOCATOR = CUSTOM
SKIP_LIBRARY_LDFLAGS = YES
PREFER_OS_CRT = YES
PREFER_CE_CRT = YES
PREFER_OS_LIBC = NO
LIBLOAD_OPTIONAL = fileioc

# ----------------------------

# The toolchain expands DEPS when reading its compile and link rules.
# Track variant changes even when no source or makefile has changed.
DEPS += $(OBJDIR)/.khicas-build-config

ifeq ($(BENCHMARK),YES)
EXTRA_CXX_SOURCES += tests/benchmark.cc
endif

include $(shell cedev-config --makefile)
include app_tools/makefile_tuning
ifeq ($(BENCHMARK),YES)
EZCXXFLAGS += -DKHICAS_BENCHMARK
endif
include app_tools/makefile_inline
include app_tools/makefile_elf
