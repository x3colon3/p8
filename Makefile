CC = g++
FLAGS = -Wall -Werror -std=c++98 -g
TEST = --coverage
CFLAGS = $(FLAGS) -MMD -MP
LFLAGS =

SRC = .
DIST = .

ARCHIVE = $(DIST)/u22765264.zip

SRCS := $(shell find $(SRC) -name '*.cpp')
HEADERS := $(shell find $(SRC) -name '*.h')
DIST_OBJS := $(patsubst $(SRC)/%.cpp,$(DIST)/%.o,$(SRCS))
-include $(DIST_OBJS:.o=.d)
DEP_OBJS := $(patsubst $(SRC)/%.cpp,$(DIST)/%.d,$(SRCS))

TARGET = $(DIST)/main
RUN_TARGETS := $(DIST_OBJS) $(DEP_OBJS) $(TARGET)
ARCHIVE_TARGETS := $(SRCS) $(HEADERS)
JUNK := $(RUN_TARGETS) $(ARCHIVE) # $(shell find -name '*.gcov.json.gz')

.PHONY: all clean run main gitignore

# main: run

clean:
	rm -rfv $(JUNK) *~

all: $(TARGET) $(ARCHIVE)

run:
	./$(TARGET)

test:
	gcov -f -m -r -j $(TARGET)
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
	$(CC) $(DIST_OBJS) -o $@ $(LFLAGS)

$(DIST)/%.o: $(SRC)/%.cpp
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(ARCHIVE): $(ARCHIVE_TARGETS)
	zip $@ -j $<

