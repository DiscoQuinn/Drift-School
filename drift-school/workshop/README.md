# Native desktop Car Workshop
workshop_app.py is the active Windows desktop application. Uses tkinter/ttk widgets and Canvas graphs, never a browser. PyInstaller bundles it and schema.json into Drift-School-Workshop.exe in package/bin. Launch from game Workshop or directly from bin. Apply writes workshop-active.xml into the supplied game profile; Restore removes it. Restart game/new lesson required.

native_launcher.h is the game-side executable launcher. build.py emits school_workshop.h whitelist and school_workshop_ui.h by copying native_launcher.h. Copy generated headers to their override locations after regenerating. Old ui.html/check-script.cjs are the superseded V22 browser implementation, not active UI.

109 native fields, same XML importer/guardrails and physics. UI previews retain prior scope: pure shared tire shape, native LSD drive engagement factor, engine/gearing, scalar mass/suspension/steering schematics. No new pivot/KPI solver or independently fitted tire axes. Existing in-game diff mode selection remains authoritative.

Actual installed XML supplies values through explicit units. Fallback count is displayed; missing fields use recorded baseline schema/native defaults. Before tuning a manually launched executable, select correct installed Z35 XML. Effective imported settings are recorded in game CSV comments.

Windows CI runs check-native.cpp assertions with /UNDEBUG, compiles game, packages native application and launches packaged executable --self-test. Self-test draws all tabs while withdrawn, tests validation/unit conversion/atomic XML export, writes result JSON and exits; packaging upload depends on pass. This is not an interactive Windows playtest.
