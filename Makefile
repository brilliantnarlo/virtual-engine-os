APP := virtual-engine-os
BUILD_DIR := build

CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS := -Iinclude

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
LDLIBS += -lgdi32 -luser32
EXEEXT := .exe
MKDIR_BUILD = if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
TOUCH = type nul > $@
REMOVE_BUILD = if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
RUN_TARGET = $(subst /,\\,$(TARGET))
else
EXEEXT :=
MKDIR_BUILD = mkdir -p $(BUILD_DIR)
TOUCH = touch $@
REMOVE_BUILD = rm -rf $(BUILD_DIR)
RUN_TARGET = ./$(TARGET)
endif

TARGET := $(BUILD_DIR)/$(APP)$(EXEEXT)

SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(SOURCES:src/%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all build run clean rebuild

all: build

build: $(TARGET)

$(TARGET): $(OBJECTS) | $(BUILD_DIR)/.dir
	$(CXX) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)/.dir
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/.dir:
	$(MKDIR_BUILD)
	$(TOUCH)

run: build
	$(RUN_TARGET) $(ARGS)

clean:
	$(REMOVE_BUILD)

rebuild: clean build

-include $(DEPS)
