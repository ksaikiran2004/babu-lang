# BABU-LANG VS Code Extension

This extension provides `.babu` language recognition, syntax highlighting, LSP diagnostics/completion/hover/definitions, and a real Run button.

## Build

From the repository root:

```sh
make
make lsp
cd vscode-extension
npm install
npm run compile
npm test
npm run package
```

On Windows with a C++17 compiler that lacks C++17 `<filesystem>`, build the server with:

```sh
make lsp CXX="C:/msys64/ucrt64/bin/g++.exe"
```

Install `babu-lang-0.1.0.vsix` with VS Code's **Extensions: Install from VSIX** command.

## Run

Open a `.babu` file. Use the visible play button in the editor toolbar, Ctrl+F5, or right-click **BABU-LANG: Run Current File**.

The Run command saves the active file and executes the repository's actual `babu.exe`/`babu` interpreter in the integrated terminal. It reuses the dedicated **BABU-LANG Run** terminal, so stdin and Ctrl+C work. Use **BABU-LANG: Stop Current Run** from the Command Palette to send Ctrl+C to that terminal.

The current interpreter MVP has no input feature. Future input features should be added only when the language implementation supports them.

## File icon

Select **BABU-LANG Icons** from **Preferences: File Icon Theme**. It maps `.babu` files to the extension's `icons/babu.svg` icon.

## Settings

- `babu.interpreterPath`: explicit interpreter executable path
- `babu.lspServerPath`: explicit BABU-LSP executable path

When unset, the extension searches the workspace root and repository root.
