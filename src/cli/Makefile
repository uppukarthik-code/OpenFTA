# Makefile for fta-cli, the headless command-line driver for the
# OpenFTA analysis engine.  Requires only a C compiler - no Java, no
# X11, no JNI.  Build with "make" in this directory; the binary is
# written to ./fta-cli.

CC      = gcc
CFLAGS  = -O2 -fcommon -Wno-implicit-function-declaration -Wno-int-conversion
LDLIBS  = -lm

L = ../lib
INCLUDES = -I$(L) -I$(L)/Appn -I$(L)/Analysis -I$(L)/PrimaryEvents \
           -I$(L)/Utilities -I$(L)/Widgets -I$(L)/Canvas -I$(L)/JNI

OBJDIR = build

vpath %.c $(L)/Appn $(L)/Analysis $(L)/PrimaryEvents $(L)/Utilities

# Analysis sources listed explicitly ("Copy of FailureStatistics.c" in
# that directory must not be compiled - duplicate symbols).
ANALYSIS_SRCS = BaseTimeEstimate.c CutSetsByAlgebraicMethod.c \
                CutSetsByComboMethod.c CutSetsCommon.c FailureStatistics.c \
                MonteCarloSimulation.c NormalisedBooleanExpressions.c \
                ProbabilityAnalysis.c

APPN_SRCS = $(notdir $(wildcard $(L)/Appn/*.c))
PED_SRCS  = $(notdir $(wildcard $(L)/PrimaryEvents/*.c))
UTIL_SRCS = $(notdir $(wildcard $(L)/Utilities/*.c))

ENGINE_SRCS = $(ANALYSIS_SRCS) $(APPN_SRCS) $(PED_SRCS) $(UTIL_SRCS)

OBJS = $(addprefix $(OBJDIR)/, $(ENGINE_SRCS:.c=.o)) \
       $(OBJDIR)/fta_cli.o $(OBJDIR)/stubs.o

fta-cli: $(OBJS)
	$(CC) -o $@ $(OBJS) $(LDLIBS)

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) fta-cli

.PHONY: clean
