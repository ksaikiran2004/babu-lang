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
const node_test_1 = require("node:test");
const assert = __importStar(require("node:assert"));
const fs = __importStar(require("fs"));
const os = __importStar(require("os"));
const path = __importStar(require("path"));
const run_1 = require("../run");
(0, node_test_1.test)("resolveInterpreterPath finds workspace executable", () => {
    const root = fs.mkdtempSync(path.join(os.tmpdir(), "babu-test-"));
    const executable = path.join(root, process.platform === "win32" ? "babu.exe" : "babu");
    fs.writeFileSync(executable, "");
    assert.equal((0, run_1.resolveInterpreterPath)("", root, root), executable);
});
(0, node_test_1.test)("executeInterpreter runs a real BABU program", async () => {
    const root = path.resolve(__dirname, "..", "..", "..");
    const interpreter = path.join(root, process.platform === "win32" ? "babu.exe" : "babu");
    if (!fs.existsSync(interpreter)) {
        assert.fail("Build babu.exe/babu before running this test.");
    }
    const source = path.join(os.tmpdir(), "babu-run-test.babu");
    fs.writeFileSync(source, 'chupi("Run test");');
    const result = await (0, run_1.executeInterpreter)(interpreter, source);
    fs.unlinkSync(source);
    assert.equal(result.exitCode, 0);
    assert.equal(result.stdout.trim(), "Run test");
    assert.equal(result.stderr, "");
});
(0, node_test_1.test)("detectIntegratedShell detects PowerShell from terminal state and default shell", () => {
    assert.equal((0, run_1.detectIntegratedShell)("pwsh", ""), "powershell");
    assert.equal((0, run_1.detectIntegratedShell)(undefined, "C:\\Windows\\System32\\WindowsPowerShell\\v1.0\\powershell.exe"), "powershell");
    assert.equal((0, run_1.detectIntegratedShell)("cmd", ""), "cmd");
    assert.equal((0, run_1.detectIntegratedShell)(undefined, "/usr/bin/bash"), "bash");
});
(0, node_test_1.test)("buildTerminalCommand adds PowerShell call operator and safely quotes Windows paths", () => {
    const interpreter = "C:\\Users\\Sai Kumar\\BABU & Tools\\babu.exe";
    const file = "C:\\Users\\Sai Kumar\\BABU $Tests\\test [1].babu";
    assert.equal((0, run_1.buildTerminalCommand)(interpreter, file, "powershell"), '& "C:\\Users\\Sai Kumar\\BABU & Tools\\babu.exe" run "C:\\Users\\Sai Kumar\\BABU `$Tests\\test [1].babu"');
});
(0, node_test_1.test)("buildTerminalCommand handles PowerShell quotes and backticks", () => {
    assert.equal((0, run_1.buildTerminalCommand)("C:\\BABU `Tools`\\babu\"quoted\".exe", "C:\\BABU Tests\\test'babu.babu", "powershell"), '& "C:\\BABU ``Tools``\\babu`"quoted`".exe" run "C:\\BABU Tests\\test\'babu.babu"');
});
(0, node_test_1.test)("buildTerminalCommand preserves Command Prompt and POSIX shell syntax", () => {
    assert.equal((0, run_1.buildTerminalCommand)("C:\\BABU Tools\\babu.exe", "C:\\BABU Tests\\test.babu", "cmd"), '"C:\\BABU Tools\\babu.exe" run "C:\\BABU Tests\\test.babu"');
    assert.equal((0, run_1.buildTerminalCommand)("/usr/local/BABU Tools/babu", "/tmp/BABU Tests/test.babu", "bash"), "'/usr/local/BABU Tools/babu' run '/tmp/BABU Tests/test.babu'");
});
