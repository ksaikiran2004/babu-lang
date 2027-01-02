const fs = require("fs");
const path = require("path");
const { spawnSync } = require("child_process");

const root = path.resolve(__dirname, "..");
const serverName = process.platform === "win32" ? "babu-lsp.exe" : "babu-lsp";
const source = path.join(root, "..", "tools", serverName);
const destination = path.join(root, "bin", serverName);

if (!fs.existsSync(source)) {
  console.error(`BABU-LSP server not found: ${source}`);
  process.exit(1);
}

fs.mkdirSync(path.dirname(destination), { recursive: true });
fs.copyFileSync(source, destination);

const vsce = process.platform === "win32"
  ? path.join(root, "node_modules", ".bin", "vsce.cmd")
  : path.join(root, "node_modules", ".bin", "vsce");
const result = spawnSync(vsce, ["package"], {
  cwd: root,
  stdio: "inherit",
  shell: process.platform === "win32"
});
process.exit(result.status === null ? 1 : result.status);
