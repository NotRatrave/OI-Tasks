const vscode = require("vscode");
const { workspace, window, Uri } = vscode;

async function fill(uri, template) {
    if (uri.path.endsWith(".c")) return;
    const info = await workspace.fs.stat(uri);
    if (info.type !== vscode.FileType.File || info.size !== 0) return;

    const text = Buffer.from(await workspace.fs.readFile(template)).toString("utf8");
    const doc = await workspace.openTextDocument(uri);
    if (doc.isDirty || doc.getText() !== "") return;

    const edit = new vscode.WorkspaceEdit();
    edit.insert(uri, new vscode.Position(0, 0), text);
    if (!await workspace.applyEdit(edit)) return;
    await doc.save();

    const editor = window.activeTextEditor;
    const line = text.split(/\r?\n/).findIndex(s => s.trim() === "void solve() {");
    if (editor?.document === doc && line >= 0) {
        const pos = new vscode.Position(line + 1, 0);
        editor.selection = new vscode.Selection(pos, pos);
    }
}

async function activate(context) {
    for (const folder of workspace.workspaceFolders ?? []) {
        const root = folder.uri;
        const template = Uri.joinPath(root, ".vscode/template.cpp.txt");
        try {
            await workspace.fs.stat(Uri.joinPath(root, ".vscode/extensions/oi-tools/package.json"));
            await workspace.fs.stat(template);
        } catch {
            continue;
        }

        // The C++ extension would send a Windows executable path to the Bash terminal.
        context.subscriptions.push(vscode.debug.registerDebugConfigurationProvider("cppdbg", {
            async resolveDebugConfiguration(target, config) {
                if (target?.uri.toString() !== root.toString() || !config.noDebug ||
                    config.name !== "OI: Debug active C++ file") return config;

                await vscode.commands.executeCommand("workbench.action.tasks.runTask", "OI: Run");
                return null;
            }
        }));

        // A creation watcher also covers Save As and files created in the terminal.
        const pattern = new vscode.RelativePattern(folder, "**/*.{cpp,cc,cxx,c++,cp,C,CPP,CC,CXX}");
        const watcher = workspace.createFileSystemWatcher(pattern, false, true, true);
        context.subscriptions.push(watcher, watcher.onDidCreate(uri => {
            fill(uri, template).catch(error => {
                if (error.code !== "FileNotFound") {
                    window.showErrorMessage("OI Tasks could not insert the template: " + error.message);
                }
            });
        }));
        await vscode.commands.executeCommand("setContext", "oiTools.active", true);
    }
}

module.exports = { activate };
