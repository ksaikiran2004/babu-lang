"use strict";
var __createBinding = (this && this.__createBinding) || (Object.create ? (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    var desc = Object.getOwnPropertyDescriptor(m, k);
    if (!desc || ("get" in desc ? !m.__esModule : desc.writable || desc.configurable)) {
      desc = { enumerable: true, get: function() { return m[k]; } };
    }
    Object.defineProperty(o, k2, desc);
}) : (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    o[k2] = m[k];
}));
var __setModuleDefault = (this && this.__setModuleDefault) || (Object.create ? (function(o, v) {
    Object.defineProperty(o, "default", { enumerable: true, value: v });
}) : function(o, v) {
    o["default"] = v;
});
var __importStar = (this && this.__importStar) || (function () {
    var ownKeys = function(o) {
        ownKeys = Object.getOwnPropertyNames || function (o) {
            var ar = [];
            for (var k in o) if (Object.prototype.hasOwnProperty.call(o, k)) ar[ar.length] = k;
            return ar;
        };
        return ownKeys(o);
    };
    return function (mod) {
        if (mod && mod.__esModule) return mod;
        var result = {};
        if (mod != null) for (var k = ownKeys(mod), i = 0; i < k.length; i++) if (k[i] !== "default") __createBinding(result, mod, k[i]);
        __setModuleDefault(result, mod);
        return result;
    };
})();
Object.defineProperty(exports, "__esModule", { value: true });
exports.activate = activate;
exports.deactivate = deactivate;
const vscode = __importStar(require("vscode"));
const path = __importStar(require("path"));
const fs = __importStar(require("fs"));
const node_1 = require("vscode-languageclient/node");
const run_1 = require("./run");
let client;
async function activate(context) {
    let runTerminal;
    const getRunTerminal = (cwd) => {
        if (runTerminal && runTerminal.exitStatus === undefined)
            return runTerminal;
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
        const interpreter = (0, run_1.resolveInterpreterPath)(configuration.get("interpreterPath", ""), workspaceRoot, context.extensionPath);
        if (!interpreter) {
            vscode.window.showErrorMessage("BABU interpreter not found. Build it with 'make' or set babu.interpreterPath.");
            return;
        }
        const terminal = getRunTerminal(path.dirname(editor.document.fileName));
        terminal.show(true);
        const shell = (0, run_1.detectIntegratedShell)(terminal.state.shell, vscode.env.shell);
        terminal.sendText((0, run_1.buildTerminalCommand)(interpreter, editor.document.fileName, shell), true);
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
    const interpreter = (0, run_1.resolveInterpreterPath)(configuration.get("interpreterPath", ""), workspaceRoot, context.extensionPath);
    const configuredServer = configuration.get("lspServerPath", "");
    const serverName = process.platform === "win32" ? "babu-lsp.exe" : "babu-lsp";
    const packagedServer = path.join(context.extensionPath, "bin", serverName);
    const repositoryServer = path.join(context.extensionPath, "..", "tools", serverName);
    const serverPath = configuredServer ||
        [packagedServer, repositoryServer].find(candidate => fs.existsSync(candidate)) ||
        "";
    if (!fs.existsSync(serverPath)) {
        vscode.window.showWarningMessage("BABU-LSP not found. Build it with 'make lsp' or package the extension with the server.");
        return;
    }
    if (!interpreter) {
        vscode.window.showWarningMessage("BABU interpreter not found. Build it with 'make'. LSP diagnostics may show an interpreter error.");
    }
    const serverOptions = {
        command: serverPath,
        args: interpreter ? ["--interpreter", interpreter] : [],
        options: workspaceRoot ? { cwd: workspaceRoot } : undefined
    };
    const clientOptions = {
        documentSelector: [{ scheme: "file", language: "babu" }],
        synchronize: { fileEvents: vscode.workspace.createFileSystemWatcher("**/*.babu") }
    };
    client = new node_1.LanguageClient("babuLanguageServer", "BABU-LANG Language Server", serverOptions, clientOptions);
    context.subscriptions.push({
        dispose: () => client?.stop()
    });
    await client.start();
}
function deactivate() {
    return client?.stop();
}
