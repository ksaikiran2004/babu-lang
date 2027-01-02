import * as vscode from "vscode";
import * as path from "path";
import * as fs from "fs";
import {
  LanguageClient,
  LanguageClientOptions,
  ServerOptions
} from "vscode-languageclient/node";
import {
  buildTerminalCommand,
  detectIntegratedShell,
  resolveInterpreterPath
} from "./run";

let client: LanguageClient | undefined;

export async function activate(context: vscode.ExtensionContext): Promise<void> {
  let runTerminal: vscode.Terminal | undefined;

  const getRunTerminal = (cwd: string): vscode.Terminal => {
    if (runTerminal && runTerminal.exitStatus === undefined) return runTerminal;
    runTerminal = vscode.window.createTerminal({
      name: "BABU-LANG Run",
      cwd
    });
    context.subscriptions.push({
      dispose: () => runTerminal?.dispose()
    });
    return runTerminal;
  };

  const runCommand = vscode.commands.registerCommand("babu.runFile", async () => {
    const editor = vscode.window.activeTextEditor;
    if (!editor || editor.document.languageId !== "babu" ||
        path.extname(editor.document.fileName).toLowerCase() !== ".babu") {
      vscode.window.showErrorMessage("Open a .babu file to run.");
      return;
    }
    await editor.document.save();
    const configuration = vscode.workspace.getConfiguration("babu");
    const workspaceRoot = vscode.workspace.workspaceFolders?.[0]?.uri.fsPath;
    const interpreter = resolveInterpreterPath(
      configuration.get<string>("interpreterPath", ""),
      workspaceRoot,
      context.extensionPath
    );
    if (!interpreter) {
      vscode.window.showErrorMessage(
        "BABU interpreter not found. Build it with 'make' or set babu.interpreterPath."
      );
      return;
    }
    const terminal = getRunTerminal(path.dirname(editor.document.fileName));
    terminal.show(true);
    const shell = detectIntegratedShell(terminal.state.shell, vscode.env.shell);
    terminal.sendText(
      buildTerminalCommand(interpreter, editor.document.fileName, shell),
      true
    );
  });
  context.subscriptions.push(runCommand);

  const stopCommand = vscode.commands.registerCommand("babu.stopRun", () => {
    if (!runTerminal || runTerminal.exitStatus !== undefined) {
      vscode.window.showInformationMessage("No BABU-LANG run is active.");
      return;
    }
    runTerminal.sendText("\x03", false);
  });
  context.subscriptions.push(stopCommand);

  const configuration = vscode.workspace.getConfiguration("babu");
  const workspaceRoot = vscode.workspace.workspaceFolders?.[0]?.uri.fsPath;
  const interpreter = resolveInterpreterPath(
    configuration.get<string>("interpreterPath", ""),
    workspaceRoot,
    context.extensionPath
  );
  const configuredServer = configuration.get<string>("lspServerPath", "");
  const serverName = process.platform === "win32" ? "babu-lsp.exe" : "babu-lsp";
  const packagedServer = path.join(context.extensionPath, "bin", serverName);
  const repositoryServer = path.join(context.extensionPath, "..", "tools", serverName);
  const serverPath = configuredServer ||
    [packagedServer, repositoryServer].find(candidate => fs.existsSync(candidate)) ||
    "";
  if (!fs.existsSync(serverPath)) {
    vscode.window.showWarningMessage(
      "BABU-LSP not found. Build it with 'make lsp' or package the extension with the server."
    );
    return;
  }
  if (!interpreter) {
    vscode.window.showWarningMessage(
      "BABU interpreter not found. Build it with 'make'. LSP diagnostics may show an interpreter error."
    );
  }
  const serverOptions: ServerOptions = {
    command: serverPath,
    args: interpreter ? ["--interpreter", interpreter] : [],
    options: workspaceRoot ? { cwd: workspaceRoot } : undefined
  };
  const clientOptions: LanguageClientOptions = {
    documentSelector: [{ scheme: "file", language: "babu" }],
    synchronize: { fileEvents: vscode.workspace.createFileSystemWatcher("**/*.babu") }
  };
  client = new LanguageClient(
    "babuLanguageServer",
    "BABU-LANG Language Server",
    serverOptions,
    clientOptions
  );
  context.subscriptions.push({
    dispose: () => client?.stop()
  });
  await client.start();
}

export function deactivate(): Thenable<void> | undefined {
  return client?.stop();
}
