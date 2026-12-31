CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2

.PHONY: all test lsp test-lsp test-extension package-extension clean

ifeq ($(OS),Windows_NT)
LSP_BINARY := tools/babu-lsp.exe
else
LSP_BINARY := tools/babu-lsp
endif

all: babu

babu: src/main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: babu
	bash tests/run_tests.sh ./babu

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
	rm -f babu tools/babu-lsp tools/babu-lsp.exe