CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
LDLIBS ?=

ifeq ($(OS),Windows_NT)
ifneq ($(filter g++ g++.exe,$(CXX)),)
CXX := C:/msys64/ucrt64/bin/g++.exe
endif
endif

ifeq ($(OS),Windows_NT)
SDL3_CFLAGS := $(shell pkg-config --cflags sdl3)
SDL3_LIBS := $(filter-out -mwindows,$(shell pkg-config --libs sdl3))
else
SDL3_CFLAGS := $(shell pkg-config --cflags sdl3)
SDL3_LIBS := $(shell pkg-config --libs sdl3)
endif

CXXFLAGS += $(SDL3_CFLAGS)
LDLIBS += $(SDL3_LIBS)

.PHONY: all test test-lexer test-check-side-effects lsp test-lsp test-extension package-extension clean

ifeq ($(OS),Windows_NT)
BABU_BINARY := babu.exe
LSP_BINARY := tools/babu-lsp.exe
LEXER_TEST_BINARY := tests/lexer_comment_test.exe
CHECK_SIDE_EFFECT_TEST_BINARY := tests/check_side_effect_test.exe
BASH ?= C:/Program Files/Git/bin/bash.exe
else
BABU_BINARY := babu
LSP_BINARY := tools/babu-lsp
LEXER_TEST_BINARY := tests/lexer_comment_test
CHECK_SIDE_EFFECT_TEST_BINARY := tests/check_side_effect_test
BASH ?= bash
endif

all: $(BABU_BINARY)

$(BABU_BINARY): src/main.cpp
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

test: $(BABU_BINARY) test-lexer test-check-side-effects
	"$(BASH)" tests/run_tests.sh ./$(BABU_BINARY)

test-lexer: $(LEXER_TEST_BINARY)
	$(LEXER_TEST_BINARY)

test-check-side-effects: $(CHECK_SIDE_EFFECT_TEST_BINARY)
	$(CHECK_SIDE_EFFECT_TEST_BINARY)

$(LEXER_TEST_BINARY): tests/lexer_comment_test.cpp src/main.cpp
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

$(CHECK_SIDE_EFFECT_TEST_BINARY): tests/check_side_effect_test.cpp src/main.cpp
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

lsp: $(LSP_BINARY)

$(LSP_BINARY): tools/babu-lsp.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test-lsp: lsp
	python tools/lsp_test.py

test-extension:
	cd vscode-extension && npm test

package-extension:
	cd vscode-extension && npm run package

clean:
	rm -f babu tools/babu-lsp tools/babu-lsp.exe tests/lexer_comment_test tests/lexer_comment_test.exe