PUBG TRAINING OVERLAY — WINDOWS x64
===================================

This is a standalone transparent desktop overlay for experimenting with
window layering and hotkeys. It draws synthetic moving targets only.

It does NOT read PUBG process memory, reveal real/hidden players, inject into
the game, modify game files, or bypass BattlEye. It is not a PUBG ESP.

HOTKEYS
-------
F8  Show / hide overlay
F9  Pause / resume synthetic targets
F10 Show / hide boxes
F11 Show / hide labels
ESC Exit

BUILD
-----
1. Upload the contents of this folder to the root of your GitHub repository.
2. Keep the workflow at .github/workflows/build.yml.
3. Commit to main, or use Actions > Build Training Overlay (Windows x64) >
   Run workflow.
4. When the workflow succeeds, download the artifact named
   PUBG-Training-Overlay-Windows-x64.

No local Python or Visual Studio installation is required. GitHub Actions
compiles the EXE on a Windows x64 runner.
