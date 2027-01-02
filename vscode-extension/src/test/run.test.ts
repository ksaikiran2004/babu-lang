import { test } from "node:test";
import * as assert from "node:assert";
import * as fs from "fs";
import * as os from "os";
import * as path from "path";
import {
  buildTerminalCommand,
  detectIntegratedShell,
  executeInterpreter,
  resolveInterpreterPath
} from "../run";

test("resolveInterpreterPath finds workspace executable", () => {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), "babu-test-"));
  const executable = path.join(root, process.platform === "win32" ? "babu.exe" : "babu");
  fs.writeFileSync(executable, "");
  assert.equal(resolveInterpreterPath("", root, root), executable);
});

test("executeInterpreter runs a real BABU program", async () => {
  const root = path.resolve(__dirname, "..", "..", "..");
  const interpreter = path.join(root, process.platform === "win32" ? "babu.exe" : "babu");
  if (!fs.existsSync(interpreter)) {
    assert.fail("Build babu.exe/babu before running this test.");
  }
  const source = path.join(os.tmpdir(), "babu-run-test.babu");
  fs.writeFileSync(source, 'chupi("Run test");');
  const result = await executeInterpreter(interpreter, source);
  fs.unlinkSync(source);
  assert.equal(result.exitCode, 0);
  assert.equal(result.stdout.trim(), "Run test");
  assert.equal(result.stderr, "");
});

test("detectIntegratedShell detects PowerShell from terminal state and default shell", () => {
  assert.equal(detectIntegratedShell("pwsh", ""), "powershell");
  assert.equal(
    detectIntegratedShell(undefined, "C:\\Windows\\System32\\WindowsPowerShell\\v1.0\\powershell.exe"),
    "powershell"
  );
  assert.equal(detectIntegratedShell("cmd", ""), "cmd");
  assert.equal(detectIntegratedShell(undefined, "/usr/bin/bash"), "bash");
});

test("buildTerminalCommand adds PowerShell call operator and safely quotes Windows paths", () => {
  const interpreter = "C:\\Users\\Sai Kumar\\BABU & Tools\\babu.exe";
  const file = "C:\\Users\\Sai Kumar\\BABU $Tests\\test [1].babu";
  assert.equal(
    buildTerminalCommand(interpreter, file, "powershell"),
    '& "C:\\Users\\Sai Kumar\\BABU & Tools\\babu.exe" run "C:\\Users\\Sai Kumar\\BABU `$Tests\\test [1].babu"'
  );
});

test("buildTerminalCommand handles PowerShell quotes and backticks", () => {
  assert.equal(
    buildTerminalCommand(
      "C:\\BABU `Tools`\\babu\"quoted\".exe",
      "C:\\BABU Tests\\test'babu.babu",
      "powershell"
    ),
    '& "C:\\BABU ``Tools``\\babu`"quoted`".exe" run "C:\\BABU Tests\\test\'babu.babu"'
  );
});

test("buildTerminalCommand preserves Command Prompt and POSIX shell syntax", () => {
  assert.equal(
    buildTerminalCommand("C:\\BABU Tools\\babu.exe", "C:\\BABU Tests\\test.babu", "cmd"),
    '"C:\\BABU Tools\\babu.exe" run "C:\\BABU Tests\\test.babu"'
  );
  assert.equal(
    buildTerminalCommand("/usr/local/BABU Tools/babu", "/tmp/BABU Tests/test.babu", "bash"),
    "'/usr/local/BABU Tools/babu' run '/tmp/BABU Tests/test.babu'"
  );
});
