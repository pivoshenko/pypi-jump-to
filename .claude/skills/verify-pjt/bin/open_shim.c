// Loaded into pjt through DYLD_INSERT_LIBRARIES by pjt-verify. The `open` crate
// hardcodes /usr/bin/open on macOS, so a PATH shim cannot intercept it. This
// library records the launcher argv to $PJT_VERIFY_LOG and runs /usr/bin/true
// in its place, so no browser opens. Every other spawn passes through untouched

#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const char *const LAUNCHER = "/usr/bin/open";
static char *const TRUE_ARGV[] = {"/usr/bin/true", NULL};

static void append_line(const char *prefix, char *const argv[]) {
    const char *log = getenv("PJT_VERIFY_LOG");
    if (!log) return;
    FILE *f = fopen(log, "a");
    if (!f) return;
    fputs(prefix, f);
    for (int i = 0; argv && argv[i]; i++) fprintf(f, "%s%s", (i || *prefix) ? "\t" : "", argv[i]);
    fputc('\n', f);
    fclose(f);
}

// The marker proves the library loaded. Without it a run may have reached the
// real launcher and opened a browser, so pjt-verify treats its absence as fatal
__attribute__((constructor)) static void mark_loaded(void) {
    char pid[32];
    snprintf(pid, sizeof pid, "%d", getpid());
    char *const argv[] = {pid, NULL};
    append_line("loaded", argv);
}

static int is_launcher(const char *path) { return path && strcmp(path, LAUNCHER) == 0; }

static int shim_posix_spawn(pid_t *pid, const char *path, const posix_spawn_file_actions_t *fa,
                            const posix_spawnattr_t *attr, char *const argv[], char *const envp[]) {
    if (is_launcher(path)) {
        append_line("", argv);
        return posix_spawn(pid, TRUE_ARGV[0], fa, attr, TRUE_ARGV, envp);
    }
    return posix_spawn(pid, path, fa, attr, argv, envp);
}

static int shim_posix_spawnp(pid_t *pid, const char *file, const posix_spawn_file_actions_t *fa,
                             const posix_spawnattr_t *attr, char *const argv[], char *const envp[]) {
    if (is_launcher(file)) {
        append_line("", argv);
        return posix_spawn(pid, TRUE_ARGV[0], fa, attr, TRUE_ARGV, envp);
    }
    return posix_spawnp(pid, file, fa, attr, argv, envp);
}

// Rust's Command falls back to fork and exec when posix_spawn cannot express the
// requested setup, so the exec family is covered as well
static int shim_execve(const char *path, char *const argv[], char *const envp[]) {
    if (is_launcher(path)) {
        append_line("", argv);
        return execve(TRUE_ARGV[0], TRUE_ARGV, envp);
    }
    return execve(path, argv, envp);
}

static int shim_execvp(const char *file, char *const argv[]) {
    if (is_launcher(file)) {
        append_line("", argv);
        return execv(TRUE_ARGV[0], TRUE_ARGV);
    }
    return execvp(file, argv);
}

__attribute__((used)) static const struct {
    const void *replacement;
    const void *original;
} interposers[] __attribute__((section("__DATA,__interpose"))) = {
    {(const void *)shim_posix_spawn, (const void *)posix_spawn},
    {(const void *)shim_posix_spawnp, (const void *)posix_spawnp},
    {(const void *)shim_execve, (const void *)execve},
    {(const void *)shim_execvp, (const void *)execvp},
};
