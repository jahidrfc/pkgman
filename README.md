# 📦 pkgman

**pkgman** is an experimental GUI tool for managing Node.js project dependencies.  
It extracts dependencies from `package.json`, displays them in a graphical interface, and (planned) allows you to check for updates and upgrade packages directly.

⚠️ **Note:** pkgman is currently in testing and exists as a broken demo. Expect incomplete functionality and experimental code.

---

## 🎯 Purpose
Keeping Node.js dependencies up to date can be a hassle. While CLI tools exist to handle this, a **visual UI** makes the process more intuitive and user-friendly. pkgman aims to fill that gap.

---

## ✨ Features (Planned)
- 📑 Parse `package.json` and list dependencies
- 🔍 Show:
  - Current installed version
  - Latest available version
  - Update status (up-to-date / outdated)
- ⬆️ Upgrade dependencies directly from the GUI
- 🎨 Visual indicators for major/minor/patch updates

---

## 🖥️ Tech Stack
- 🖼️ **Qt/QML** for GUI
- ⚙️ **Node.js / npm** for dependency management
- 🔗 Experimental integration between frontend and backend

---

## 📂 Repository Structure
- `prototype/` → early experiments with Qt/QML components
- `src/` → main application code (work in progress)

---

## 💡 Future Direction
- 🔄 Transition to **React + Electron** for better convenience and cross-platform support  
- 🌐 Option to run as a desktop app or directly as a web app  
- 🎨 Improve UI consistency (Qt’s Material Design styles were found to be inconsistent with the original spec)

---

## 📝 Note on Commit History
- This repository contains a **retrospective upload** of code originally developed under NDA or in a private context.  
- For confidentiality and security reasons, the original commit history has been stripped.  
- The purpose of this repository is to **showcase technical work, design decisions, and lessons learned**, rather than provide a full chronological development record.
