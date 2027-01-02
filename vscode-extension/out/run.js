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
exports.detectIntegratedShell = detectIntegratedShell;
exports.buildTerminalCommand = buildTerminalCommand;
exports.resolveInterpreterPath = resolveInterpreterPath;
exports.executeInterpreter = executeInterpreter;
const child_process_1 = require("child_process");
const fs = __importStar(require("fs"));
const path = __importStar(require("path"));
function detectIntegratedShell(terminalShell, defaultShell) {
    const shell = (terminalShell || defaultShell).toLowerCase().replace(/\\/g, "/");
    const base = shell.split("/").pop()?.replace(/\.exe$/, "") || "";
    if (base === "pwsh" || base === "powershell")
        return "powershell";
    if (base === "cmd")
        return "cmd";
    if (base === "git-bash" || base === "gitbash")
        return "gitbash";
    if (base === "bash")
        return "bash";
    if (base === "fish")
        return "fish";
    if (base === "csh" || base === "tcsh")
        return "csh";
    if (base === "ksh")
        return "ksh";
    if (base === "nu")
        return "nu";
    if (base === "sh")
        return "sh";
    if (base === "wsl")
        return "wsl";
    if (base === "xonsh")
        return "xonsh";
    if (base === "zsh")
        return "zsh";
    return "other";
}
function quotePowerShell(value) {
    return `"${value.replace(/`/g, "``").replace(/\$/g, "`$").replace(/"/g, '`"')}"`;
}
function quotePosix(value) {
    return `'${value.replace(/'/g, `'\\''`)}'`;
}
function windowsPathToGitBash(value) {
    return value.replace(/^([A-Za-z]):\\/, "$1:/").replace(/\\/g, "/");
}
function windowsPathToWsl(value) {
    const drive = value.match(/^([A-Za-z]):\\/);
    if (!drive)
        return value.replace(/\\/g, "/");
    return `/mnt/${drive[1].toLowerCase()}${value.slice(2).replace(/\\/g, "/")}`;
}
function buildTerminalCommand(interpreterPath, filePath, shell) {
    if (shell === "powershell") {
        return `& ${quotePowerShell(interpreterPath)} run ${quotePowerShell(filePath)}`;
    }
    if (shell === "cmd") {
        return `"${interpreterPath}" run "${filePath}"`;
    }
    if (shell === "gitbash") {
        const interpreter = windowsPathToGitBash(interpreterPath);
        const file = windowsPathToGitBash(filePath);
        return `${quotePosix(interpreter)} run ${quotePosix(file)}`;
    }
    if (shell === "wsl") {
        const interpreter = windowsPathToWsl(interpreterPath);
        const file = windowsPathToWsl(filePath);
        return `${quotePosix(interpreter)} run ${quotePosix(file)}`;
    }
    if (shell === "nu") {
        return `^${quotePosix(interpreterPath)} run ${quotePosix(filePath)}`;
    }
    return `${quotePosix(interpreterPath)} run ${quotePosix(filePath)}`;
}
function resolveInterpreterPath(configuredPath, workspaceRoot, extensionPath) {
    if (configuredPath && fs.existsSync(configuredPath))
        return configuredPath;
    const candidates = [
        workspaceRoot ? path.join(workspaceRoot, process.platform === "win32" ? "babu.exe" : "babu") : "",
        workspaceRoot ? path.join(workspaceRoot, "babu") : "",
        path.join(extensionPath, "..", process.platform === "win32" ? "babu.exe" : "babu"),
        path.join(extensionPath, "..", "babu")
    ].filter(Boolean);
    return candidates.find(candidate => fs.existsSync(candidate));
}
function executeInterpreter(interpreterPath, filePath) {
    return new Promise(resolve => {
        const child = (0, child_process_1.spawn)(interpreterPath, ["run", filePath], {
            cwd: path.dirname(filePath),
            windowsHide: true
        });
        let stdout = "";
        let stderr = "";
        child.stdout.on("data", data => stdout += data.toString());
        child.stderr.on("data", data => stderr += data.toString());
        child.on("error", error => resolve({
            exitCode: null,
            stdout,
            stderr,
            error: error.message
        }));
        child.on("close", exitCode => resolve({ exitCode, stdout, stderr }));
    });
}
