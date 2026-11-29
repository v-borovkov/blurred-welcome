# Blurred Welcome

> **Note:** Blurred Welcome is currently in **alpha**. While core features and automated tests are in place, please report any compositor-specific quirks or edge cases via GitHub Issues.

Onboarding wizard and interactive desktop blueprint for the **Blurred Desktop Suite** on Wayfire/Wayland.

## Features
- **4-Step Frosted Superellipse Wizard:**
  1. Hero welcome screen with custom Cairo superellipse glass emblem.
  2. Annotated **Desktop Blueprint** diagram highlighting the 3 top panel capsules, frosted windows, dock, and Start Menu launcher.
  3. Interactive quick-launch tour of **Blurred Panel & Dock**, **Blurred Files & Viewer**, and **Blurred Control Center**.
  4. Live **Glass & Accent Style** presets + **"Show Welcome Screen on Startup"** toggle (`~/.config/blurred/welcome.ini`).
- **Autostart Support:** Run `blurred_welcome --autostart` at session startup; exits silently if disabled by the user.

## Build & Install
```bash
make
sudo make install
```
