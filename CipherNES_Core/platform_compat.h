#pragma once

// Created by Jacob Hodgkins
// Linux host-platform helpers shared by the CipherNES core and frontend.

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <sys/stat.h>


#include <dirent.h>
#include <dlfcn.h>
#include <limits.h>
#include <sys/types.h>
#include <pwd.h>
#include <unistd.h>

inline int ciphernes_lstat(const char* path, struct stat* st) {
    return ::lstat(path, st);
}

inline bool ciphernes_make_dir(const std::string& path) {
    if (::mkdir(path.c_str(), 0755) == 0) return true;
    return errno == EEXIST;
}

inline bool ciphernes_remove_file(const std::string& path) {
    return ::unlink(path.c_str()) == 0 || errno == ENOENT;
}

inline bool ciphernes_remove_dir(const std::string& path) {
    return ::rmdir(path.c_str()) == 0 || errno == ENOENT;
}

inline char* ciphernes_realpath(const char* path, char* resolved) {
    return ::realpath(path, resolved);
}

inline std::string ciphernes_executable_path() {
    char path[PATH_MAX + 1] = {};
    const ssize_t n = ::readlink("/proc/self/exe", path, PATH_MAX);
    if (n <= 0 || n > PATH_MAX) return std::string();
    return std::string(path, path + n);
}

inline std::string ciphernes_executable_directory() {
    const std::string path = ciphernes_executable_path();
    const size_t slash = path.find_last_of("/\\");
    return slash == std::string::npos ? std::string() : path.substr(0, slash);
}

inline std::string ciphernes_home_directory() {
    const char* home = std::getenv("HOME");
    if (home && home[0] == '/') return std::string(home);
    const struct passwd* pw = ::getpwuid(::getuid());
    return pw && pw->pw_dir && pw->pw_dir[0] == '/' ? std::string(pw->pw_dir) : std::string();
}

inline bool ciphernes_launch_process(const char* executable, const char* const* argv, const char* workingDirectory) {
    if (!executable || !*executable) return false;
    const pid_t pid = ::fork();
    if (pid < 0) return false;
    if (pid == 0) {
        if (workingDirectory && *workingDirectory) (void)::chdir(workingDirectory);
        if (argv && argv[0]) {
            std::vector<char*> mutableArgv;
            for (size_t i = 0; argv[i]; ++i) mutableArgv.push_back(const_cast<char*>(argv[i]));
            mutableArgv.push_back(NULL);
            ::execvp(executable, &mutableArgv[0]);
        } else {
            char* args[2] = { const_cast<char*>(executable), NULL };
            ::execvp(executable, args);
        }
        ::_exit(127);
    }
    return true;
}

inline bool ciphernes_open_folder(const char* path) {
    if (!path || !*path) return false;
    const char* command = "xdg-open";
    const char* args[3] = { command, path, NULL };
    return ciphernes_launch_process(command, args, NULL);
}



// CipherNES user-writable runtime directory.  All platforms use the same
// relative layout; only the operating-system application-data base differs.
// CIPHERNES_RUNTIME_DIR deliberately overrides the default for isolated tests.
inline std::string ciphernes_runtime_directory() {
    const char* overridePath = std::getenv("CIPHERNES_RUNTIME_DIR");
    if (overridePath && *overridePath) return std::string(overridePath);
    // This project intentionally uses ~/.local/share even when XDG_DATA_HOME
    // is set, per the CipherNES project-specific data-location requirement.
    const std::string home = ciphernes_home_directory();
    return home.empty() ? std::string() : home + "/.local/share/HodgkinsStudios/CipherNES";
}

inline bool ciphernes_ensure_directory_tree(const std::string& path) {
    if (path.empty()) return false;
    std::string component;
    for (size_t i = 0; i < path.size(); ++i) {
        const char c = path[i];
        component += c;
        if (c != '/' && c != '\\' && i + 1 != path.size()) continue;
        if (component.size() == 1 && (c == '/' || c == '\\')) continue;
        if (component.size() == 3 && component[1] == ':') continue;
        // Do not mistake an existing regular file for an existing directory.
        if (!ciphernes_make_dir(component)) return false;
        struct stat st = {};
        if (::stat(component.c_str(), &st) != 0 || !(st.st_mode & S_IFDIR)) return false;
    }
    return true;
}

inline bool ciphernes_initialise_runtime_directory() {
    const std::string base = ciphernes_runtime_directory();
    if (!ciphernes_ensure_directory_tree(base)) return false;
    const char* folders[] = {"SaveState", "Saves", "Screenshots", "Videos", "Cheats", "TAS", "bios", "logs", "roms", "config", "GG", "Cassettes", "Recordings", "Recordings/Audio", "cache", "cache/roms"};
    const char separator = '/';
    for (size_t i = 0; i < sizeof(folders) / sizeof(folders[0]); ++i) {
        if (!ciphernes_ensure_directory_tree(base + separator + folders[i])) return false;
    }
    return true;
}
