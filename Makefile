CXX      := g++
SRC_DIR  := src
INC_DIR  := include
TEST_DIR := tests

CPPFLAGS := -I$(INC_DIR) -MMD -MP
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
LDFLAGS  :=

# Platform & shell detection (Linux, macOS, Windows MSYS2/Git Bash, Windows CMD/PowerShell)
ifeq ($(OS),Windows_NT)
    EXE := .exe
    ifeq ($(strip $(shell echo %OS%)),Windows_NT)
        USE_CMD := 1
    endif
else
    EXE :=
endif

ifdef USE_CMD
    MKDIR   = @if not exist "$(subst /,\,$(patsubst %/,%,$(1)))" mkdir "$(subst /,\,$(patsubst %/,%,$(1)))"
    RMDIR   = @if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
    RUN_BIN = $(subst /,\,$(1))
    NOOP    = @rem
else
    MKDIR   = @mkdir -p "$(1)"
    RMDIR   = rm -rf "$(1)"
    RUN_BIN = ./$(1)
    NOOP    = @:
endif

BUILD_DIR    := build
BIN_DIR      := $(BUILD_DIR)/bin
OBJ_DIR      := $(BUILD_DIR)/obj
TEST_OBJ_DIR := $(OBJ_DIR)/tests
TEST_BIN_DIR := $(BIN_DIR)/tests

TARGET   := $(BIN_DIR)/course_registration_system$(EXE)
MAIN_SRC := $(wildcard $(SRC_DIR)/main.cpp)
ALL_SRCS := $(wildcard $(SRC_DIR)/*.cpp)
LIB_SRCS := $(filter-out $(SRC_DIR)/main.cpp, $(ALL_SRCS))
LIB_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(LIB_SRCS))
MAIN_OBJ := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(MAIN_SRC))

TEST_SRCS := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJS := $(patsubst $(TEST_DIR)/%.cpp, $(TEST_OBJ_DIR)/%.o, $(TEST_SRCS))
TEST_BINS := $(patsubst $(TEST_DIR)/%.cpp, $(TEST_BIN_DIR)/%$(EXE), $(TEST_SRCS))
TEST_RUNS := $(patsubst $(TEST_DIR)/%.cpp, run-test-%, $(TEST_SRCS))

DEPS := $(LIB_OBJS:.o=.d) $(MAIN_OBJ:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all app tests test run clean rebuild help $(TEST_RUNS)
.SECONDARY: $(TEST_OBJS)

ifneq ($(MAIN_SRC),)
all: $(TARGET) $(TEST_BINS)
else
all: $(LIB_OBJS) $(TEST_BINS)
endif

app: $(TARGET)

$(TARGET): $(LIB_OBJS) $(MAIN_OBJ)
ifeq ($(MAIN_SRC),)
	@echo Error: $(SRC_DIR)/main.cpp not found.
	@exit 1
else
	$(call MKDIR,$(dir $@))
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)
endif

tests: $(TEST_BINS)

test: $(TEST_RUNS)

ifneq ($(TEST_RUNS),)
$(TEST_RUNS): run-test-%: $(TEST_BIN_DIR)/%$(EXE)
	@echo Running $<...
	$(call RUN_BIN,$<)
endif

run: $(TARGET)
	$(call RUN_BIN,$(TARGET))

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(call MKDIR,$(dir $@))
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.cpp
	$(call MKDIR,$(dir $@))
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST_BIN_DIR)/%$(EXE): $(TEST_OBJ_DIR)/%.o $(LIB_OBJS)
	$(call MKDIR,$(dir $@))
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	$(call RMDIR,$(BUILD_DIR))

rebuild: clean all

help:
	@$(info Available targets:)
	@$(info   make                 - Build library objects and tests (plus app if $(SRC_DIR)/main.cpp exists))
	@$(info   make tests           - Build all unit tests into $(TEST_BIN_DIR)/)
	@$(info   make test            - Build and run all unit tests)
	@$(info   make run-test-NAME   - Build and run a single test (e.g. make run-test-Test_WP07))
	@$(info   make app             - Build main application into $(BIN_DIR)/ (requires $(SRC_DIR)/main.cpp))
	@$(info   make run             - Build and run main application)
	@$(info   make clean           - Remove build artifacts ($(BUILD_DIR)/))
	@$(info   make rebuild         - Clean and rebuild everything)
	$(NOOP)

-include $(DEPS)
