# FS-SORTER // C++20 CLI File Sorter

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-111111?style=for-the-badge&logo=linux&logoColor=white)
![Filesystem](https://img.shields.io/badge/API-std%3A%3Afilesystem-222222?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active%20Build-00ff88?style=for-the-badge)

> Zero-shell-overhead CLI file organizer built on `std::filesystem`, case-insensitive extension routing, and non-throwing `std::error_code` paths.

---

## Vision

Chaos inside `~/Downloads` slows down everything. **FS-SORTER** is a terminal-first C++20 utility that scans a target directory, normalizes file extensions, creates destination buckets on demand, and moves regular files atomically via `std::filesystem::rename` — without spawning brittle `mv` subshells.

## Architecture & Data Flow

```text
[CLI Input: ~ / ~/Downloads / path]
                 │
                 ▼
      gethomepath() + path join
                 │
                 ▼
  directory_iterator (error_code)
                 │
        is_regular_file() ──(false)──▶ skip
                 │
               (true)
                 ▼
   extension() ─▶ std::transform (tolower)
                 │
                 ▼
       category_for_ext(ext)
                 │
      ┌──────────┼──────────┐
      ▼          ▼          ▼
   Video     Documents   Pictures
      └──────────┼──────────┘
                 ▼
  create_directories() + rename(..., ec)
