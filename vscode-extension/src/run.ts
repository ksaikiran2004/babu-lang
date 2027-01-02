import { spawn } from "child_process";
import * as fs from "fs";
import * as path from "path";

export interface RunResult {
  exitCode: number | null;
  stdout: string;
  stderr: string;
  error?: string;
}

export type IntegratedShell =
  | "powershell"
  | "cmd"
  | "bash"
  | "gitbash"
  | "fish"
  | "csh"
  | "ksh"
  | "nu"
  | "sh"
  | "wsl"
  | "xonsh"
  | "zsh"
  | "other";

export function detectIntegratedShell(
  terminalShell: string | undefined,
  defaultShell: string
): IntegratedShell {
  const shell = (terminalShell || defaultShell).toLowerCase().replace(/\\/g, "/");
  const base = shell.split("/").pop()?.replace(/\.exe$/, "") || "";
  if (base === "pwsh" || base === "powershell") return "powershell";
  if (base === "cmd") return "cmd";
  if (base === "git-bash" || base === "gitbash") return "gitbash";
  if (base === "bash") return "bash";
  if (base === "fish") return "fish";
  if (base === "csh" || base === "tcsh") return "csh";
  if (base === "ksh") return "ksh";
  if (base === "nu") return "nu";
  if (base === "sh") return "sh";
  if (base === "wsl") return "wsl";
  if (base === "xonsh") return "xonsh";
  if (base === "zsh") return "zsh";
  return "other";
}

function quotePowerShell(value: string): string {
  return `"${value.replace(/`/g, "``").replace(/\$/g, "`$").replace(/"/g, '`"')}"`;
}

function quotePosix(value: string): string {
  return `'${value.replace(/'/g, `'\\''`)}'`;
}

function windowsPathToGitBash(value: string): string {
  return value.replace(/^([A-Za-z]):\\/, "$1:/").replace(/\\/g, "/");
}

function windowsPathToWsl(value: string): string {
  const drive = value.match(/^([A-Za-z]):\\/);
  if (!drive) return value.replace(/\\/g, "/");
  return `/mnt/${drive[1].toLowerCase()}${value.slice(2).replace(/\\/g, "/")}`;
}

export function buildTerminalCommand(
  interpreterPath: string,
  filePath: string,
  shell: IntegratedShell
): string {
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

export function resolveInterpreterPath(
  configuredPath: string,
  workspaceRoot: string | undefined,
  extensionPath: string
): string | undefined {
  if (configuredPath && fs.existsSync(configuredPath)) return configuredPath;
  const candidates = [
    workspaceRoot ? path.join(workspaceRoot, process.platform === "win32" ? "babu.exe" : "babu") : "",
    workspaceRoot ? path.join(workspaceRoot, "babu") : "",
    path.join(extensionPath, "..", process.platform === "win32" ? "babu.exe" : "babu"),
    path.join(extensionPath, "..", "babu")
  ].filter(Boolean);
  return candidates.find(candidate => fs.existsSync(candidate));
}

export function executeInterpreter(interpreterPath: string, filePath: string): Promise<RunResult> {
  return new Promise(resolve => {
    const child = spawn(interpreterPath, ["run", filePath], {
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
