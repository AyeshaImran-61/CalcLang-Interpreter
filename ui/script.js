
"use strict";

const $ = id => document.getElementById(id);

const editor = $("codeEditor");
const highlightLayer = $("highlightLayer");
const lineNumbers = $("lineNumbers");
const runButton = $("runButton");
const analyzeButton = $("analyzeButton");

let fontSize = 14;
let busy = false;
let toastTimer;

const examples = {
    basic: `# Basic arithmetic

print 10 + 5;
print 10 - 5;
print 10 * 5;
print 10 / 5;`,

    variables: `# Variables and assignment

x = 10;
y = 20;
total = x + y;

print x;
print y;
print total;

x = x + 5;
print x;`,

    precedence: `# Operator precedence

print 2 + 3 * 4;
print (2 + 3) * 4;

# Right-associative exponentiation
print 2 ^ 3 ^ 2;

# Unary operators
print -2 ^ 2;
print 2 ^ -2;`,

    nested: `# Nested expressions

a = 5;
b = 10;
c = 2;

result = (a + b) * (c ^ 2);
print result;`,

    comments: `# Comments and decimal calculations

price = 12.5;
quantity = 4;

total = price * quantity;

print total;
print 100 / 4;`,

    lexical: `# Unexpected character example
print 10 @ 5;`,

    syntax: `# Missing semicolon example
x = 10
print x;`,

    runtime: `# Division by zero example
print 10 / 0;`
};

// --------------------------------------------------
// USER FEEDBACK
// --------------------------------------------------

function toast(message) {
    $("toast").textContent = message;
    $("toast").classList.add("show");
    clearTimeout(toastTimer);

    toastTimer = setTimeout(() => {
        $("toast").classList.remove("show");
    }, 2500);
}

function setBusy(value) {
    busy = value;
    runButton.disabled = value;
    analyzeButton.disabled = value;

    runButton.textContent = value ? "◌ Running..." : "▶ Run Program";
}

// --------------------------------------------------
// SYNTAX HIGHLIGHTING
// --------------------------------------------------

function escapeHTML(value) {
    return value.replace(/[&<>"']/g, character => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[character]);
}

function highlightCode(source) {
    const tokens = /#[^\n]*|\bprint\b|\b\d+(?:\.\d+)?\b|[()+\-*/^=;]|\b[A-Za-z_][A-Za-z0-9_]*\b/g;

    let output = "";
    let last = 0;
    let match;

    while ((match = tokens.exec(source)) !== null) {
        output += escapeHTML(source.slice(last, match.index));

        const value = match[0];
        let className = "syntax-identifier";

        if (value.startsWith("#")) {
            className = "syntax-comment";
        } else if (value === "print") {
            className = "syntax-keyword";
        } else if (/^\d/.test(value)) {
            className = "syntax-number";
        } else if (/^[()+\-*/^=;]$/.test(value)) {
            className = "syntax-operator";
        }

        output += `<span class="${className}">${escapeHTML(value)}</span>`;
        last = tokens.lastIndex;
    }

    output += escapeHTML(source.slice(last));

    // Preserve final empty line and trailing whitespace.
    return output + "\n";
}

function updateEditorDisplay() {
    const source = editor.value;

    highlightLayer.innerHTML = highlightCode(source);

    const lineCount = Math.max(1, source.split("\n").length);
    lineNumbers.textContent = Array.from(
        { length: lineCount },
        (_, index) => index + 1
    ).join("\n");

    updateCursor();
    syncEditorScroll();
}

function syncEditorScroll() {
    highlightLayer.scrollTop = editor.scrollTop;
    highlightLayer.scrollLeft = editor.scrollLeft;
    lineNumbers.scrollTop = editor.scrollTop;
}

function updateCursor() {
    const before = editor.value.slice(0, editor.selectionStart);
    const parts = before.split("\n");

    $("cursorPosition").textContent =
        `Ln ${parts.length}, Col ${parts[parts.length - 1].length + 1}`;
}

editor.addEventListener("input", () => {
    updateEditorDisplay();
    $("saveStatus").textContent = "Modified";
});

editor.addEventListener("click", updateCursor);
editor.addEventListener("keyup", updateCursor);
editor.addEventListener("scroll", syncEditorScroll);

// --------------------------------------------------
// EDITOR KEYBOARD FEATURES
// --------------------------------------------------

editor.addEventListener("keydown", event => {
    if (event.key === "Tab") {
        event.preventDefault();

        const start = editor.selectionStart;
        const end = editor.selectionEnd;

        editor.setRangeText("    ", start, end, "end");
        updateEditorDisplay();
        return;
    }

    if (event.key === "Enter" && event.ctrlKey) {
        event.preventDefault();
        runProgram();
        return;
    }

    const pairs = {
        "(": ")",
        "[": "]",
        "{": "}"
    };

    if (pairs[event.key] && editor.selectionStart === editor.selectionEnd) {
        event.preventDefault();

        const start = editor.selectionStart;
        editor.setRangeText(
            event.key + pairs[event.key],
            start,
            start,
            "end"
        );

        editor.selectionStart = start + 1;
        editor.selectionEnd = start + 1;
        updateEditorDisplay();
    }
});

// --------------------------------------------------
// SERVER HEALTH
// --------------------------------------------------

async function checkHealth() {
    try {
        const response = await fetch("/health", { cache: "no-store" });

        if (!response.ok) throw new Error("Health check failed");

        const data = await response.json();

        const online = data.status === "online";
        const compiler = data.compiler === true;

        $("serverDot").className =
            "status-dot " + (online && compiler ? "online" : "offline");

        $("serverStatus").textContent =
            online && compiler ? "Compiler Online" :
            online ? "Compiler Missing" : "Server Offline";

        $("footerServerStatus").textContent =
            online && compiler ? "C++ compiler connected" :
            "Compiler is unavailable";

    } catch {
        $("serverDot").className = "status-dot offline";
        $("serverStatus").textContent = "Connection Failed";
        $("footerServerStatus").textContent = "Backend connection unavailable";
    }
}

// --------------------------------------------------
// TABS
// --------------------------------------------------

function openTab(name) {
    document.querySelectorAll(".tab").forEach(tab => {
        tab.classList.toggle("active", tab.dataset.tab === name);
    });

    document.querySelectorAll(".tab-content").forEach(panel => {
        panel.classList.toggle("active", panel.id === name + "Tab");
    });
}

document.querySelectorAll(".tab").forEach(tab => {
    tab.addEventListener("click", () => openTab(tab.dataset.tab));
});

// --------------------------------------------------
// DIAGNOSTICS
// --------------------------------------------------

function showDiagnostic(success, message) {
    const box = $("diagnosticsContent");
    box.className = "diagnostic-message" + (success ? "" : " error");
    box.replaceChildren();

    const symbol = document.createElement("span");
    symbol.className = "diagnostic-symbol";
    symbol.textContent = success ? "✓" : "!";

    const content = document.createElement("div");

    const heading = document.createElement("strong");
    heading.textContent = success ? "Execution successful" : "Compiler error";

    const description = document.createElement("p");
    description.textContent = message;

    content.append(heading, description);
    box.append(symbol, content);
}

// --------------------------------------------------
// RUN PROGRAM: POST /run
// --------------------------------------------------

async function runProgram() {
    if (busy) return;

    const source = editor.value;

    if (!source.trim()) {
        toast("Write a CalcLang program first.");
        editor.focus();
        return;
    }

    setBusy(true);
    openTab("output");

    $("outputContent").textContent = "Executing C++ interpreter...";
    $("executionStatus").textContent = "Running";
    $("executionTime").textContent = "—";
    $("exitCode").textContent = "—";

    const start = performance.now();

    try {
        const response = await fetch("/run", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ source })
        });

        const data = await response.json();
        const elapsed = performance.now() - start;

        $("executionTime").textContent = elapsed.toFixed(2) + " ms";
        $("exitCode").textContent =
            data.returncode ?? response.status;

        if (!response.ok) {
            throw new Error(data.error || "Server request failed.");
        }

        if (data.success) {
            $("executionStatus").textContent = "Success";

            $("outputContent").textContent =
                data.stdout.trim() ||
                "Program completed successfully. No print output.";

            showDiagnostic(true, "Program completed without compiler errors.");
            toast("Program executed successfully.");
        } else {
            $("executionStatus").textContent = "Failed";

            const errorText = data.stderr || data.stdout || "Execution failed.";

            $("outputContent").textContent = errorText;
            showDiagnostic(false, errorText);

            openTab("diagnostics");
            toast("Program execution failed.");
        }

    } catch (error) {
        $("executionStatus").textContent = "Connection Error";
        $("outputContent").textContent = error.message;
        showDiagnostic(false, error.message);
        openTab("diagnostics");
        toast("Could not connect to the compiler.");

    } finally {
        setBusy(false);
    }
}

// --------------------------------------------------
// TOKEN ANALYZER: POST /tokens
// --------------------------------------------------

async function analyzeTokens() {
    if (busy) return;

    const source = editor.value;

    if (!source.trim()) {
        toast("Write a program before analyzing tokens.");
        return;
    }

    setBusy(true);
    openTab("tokens");

    $("tokenTableBody").innerHTML =
        '<tr><td colspan="5" class="empty-cell">Scanning source code...</td></tr>';

    try {
        const response = await fetch("/tokens", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ source })
        });

        const data = await response.json();

        if (!response.ok) {
            throw new Error(data.error || "Token analysis request failed.");
        }

        if (!data.success) {
            renderTokenError(data.stderr || data.stdout || "Lexical analysis failed.");
            showDiagnostic(false, data.stderr || "Lexical analysis failed.");
            openTab("diagnostics");
            return;
        }

        renderTokens(data.stdout);
        toast("Token analysis completed.");

    } catch (error) {
        renderTokenError(error.message);
        toast("Token analysis failed.");

    } finally {
        setBusy(false);
    }
}

function renderTokenError(message) {
    const body = $("tokenTableBody");
    body.replaceChildren();

    const row = document.createElement("tr");
    const cell = document.createElement("td");

    cell.colSpan = 5;
    cell.className = "empty-cell";
    cell.textContent = message;

    row.appendChild(cell);
    body.appendChild(row);
}

function renderTokens(raw) {
    const body = $("tokenTableBody");
    body.replaceChildren();

    const lines = raw.split(/\r?\n/);

    // Matches the fixed-width table produced by the C++ token printer.
    const tokenRows = lines
        .filter(line => line.includes("<EOF>") || /^\s*[A-Z_]+\s+/.test(line))
        .filter(line => !line.includes("TOKEN TYPE"));

    let count = 0;

    for (const line of tokenRows) {
        const match = line.match(
            /^\s*(\S+)\s+(.+?)\s+(\d+)\s+(\d+)\s*$/
        );

        if (!match) continue;

        const [, type, lexeme, lineNumber, column] = match;

        const row = document.createElement("tr");

        [++count, type, lexeme, lineNumber, column].forEach(value => {
            const cell = document.createElement("td");
            cell.textContent = value;
            row.appendChild(cell);
        });

        body.appendChild(row);
    }

    if (count === 0) {
        renderTokenError("No token rows could be read from the scanner output.");
    }
}

// --------------------------------------------------
// EXAMPLE PROGRAMS
// --------------------------------------------------

function loadExample(name) {
    if (!(name in examples)) return;

    editor.value = examples[name];
    updateEditorDisplay();

    $("saveStatus").textContent = "Example loaded";
    $("executionStatus").textContent = "Not executed";
    $("executionTime").textContent = "—";
    $("exitCode").textContent = "—";
    $("outputContent").textContent = "Example loaded. Click Run Program.";

    toast("Example loaded.");
    editor.focus();
}

document.querySelectorAll("[data-example]").forEach(button => {
    button.addEventListener("click", () => {
        loadExample(button.dataset.example);
    });
});

$("examplesButton").addEventListener("click", () => {
    loadExample("basic");
});

// --------------------------------------------------
// BUTTONS
// --------------------------------------------------

runButton.addEventListener("click", runProgram);
analyzeButton.addEventListener("click", analyzeTokens);

$("clearButton").addEventListener("click", () => {
    editor.value = "";
    updateEditorDisplay();
    $("saveStatus").textContent = "Local editor";
    editor.focus();
    toast("Editor cleared.");
});

$("clearOutputButton").addEventListener("click", () => {
    $("outputContent").textContent = "Output cleared.";
    renderTokenError("No token results.");
    showDiagnostic(true, "No diagnostics available.");
    toast("Results cleared.");
});

$("fontIncrease").addEventListener("click", () => {
    fontSize = Math.min(fontSize + 1, 22);
    document.documentElement.style.setProperty("--font-size", fontSize + "px");
});

$("fontDecrease").addEventListener("click", () => {
    fontSize = Math.max(fontSize - 1, 10);
    document.documentElement.style.setProperty("--font-size", fontSize + "px");
});

// --------------------------------------------------
// ABOUT MODAL
// --------------------------------------------------

const modal = $("aboutModal");

$("aboutButton").addEventListener("click", () => {
    modal.classList.remove("hidden");
});

$("closeModal").addEventListener("click", () => {
    modal.classList.add("hidden");
});

modal.addEventListener("click", event => {
    if (event.target === modal) modal.classList.add("hidden");
});

// --------------------------------------------------
// INITIALIZATION
// --------------------------------------------------

loadExample("basic");
checkHealth();
setInterval(checkHealth, 10000);
