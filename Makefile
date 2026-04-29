SRC = .
DIST = .
ARCHIVE = $(DIST)/u22765264.zip
TARGET = $(DIST)/main

CC = g++
FLAGS = -Wall -Werror -std=c++98 -g -MMD -MP
COVERAGE_FLAGS := --coverage
LFLAGS =

SRCS := $(shell find $(SRC) -name '*.cpp')
HEADERS := $(shell find $(SRC) -name '*.h')
DIST_OBJS := $(patsubst $(SRC)/%.cpp,$(DIST)/%.o,$(SRCS))
-include $(DIST_OBJS:.o=.d)
DEP_OBJS := $(patsubst $(SRC)/%.cpp,$(DIST)/%.d,$(SRCS))

RUN_TARGETS := $(DIST_OBJS) $(DEP_OBJS) $(TARGET)
ARCHIVE_TARGETS := $(SRCS) $(HEADERS)
JUNK := $(RUN_TARGETS) $(ARCHIVE) \
	$(shell find -name '*.gcov.json.gz' -o -name '*.gcno' -o -name \
	'*.gcov' -o -name '*.gcda')

.PHONY: all clean run main gitignore test coverage

clean:
	rm -rfv $(JUNK) *~

all: $(TARGET) $(ARCHIVE)

run:
	./$(TARGET)

coverage: $(TARGET)
	./$(TARGET)
	gcov -f -m -r -j main

gitignore:
	touch .gitignore
	echo "*" > .gitignore
	echo "$(SRC) $(ARCHIVE_TARGETS) Makefile flake.nix flake.lock \
		.gitignore README* .envrc" |\
		xargs -n 1 |\
		awk '{ print "!" $$1 }' |\
		sed 's/^\!\.\//\!/' \
		>> .gitignore

$(TARGET): $(DIST_OBJS)
	mkdir -p $(dir $@)
	$(CC) $(DIST_OBJS) -o $@ $(LFLAGS) $(COVERAGE_FLAGS)

$(DIST)/%.o: $(SRC)/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(FLAGS) $(COVERAGE_FLAGS) -c $< -o $@

$(ARCHIVE): $(ARCHIVE_TARGETS)
	zip $@ -j $^

