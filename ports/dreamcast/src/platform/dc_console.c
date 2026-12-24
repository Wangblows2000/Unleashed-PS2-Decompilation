/* stdin / stdout / stderr on dbgio, in the place of KOS's fs_pty.o: that is where the three descriptors come from, but its
 * directory and pipe code (8 KB of .text with newlib's sscanf and strtod, which nothing else links: 25 KB) and its four
 * 1 KiB buffers serve pseudo terminals, and there are none here.  The handler keeps the name "/pty": KOS's isatty() asks
 * for it, and stdout is line buffered because of that. */
#include <kos/fs.h>
#include <kos/fs_pty.h>
#include <kos/dbgio.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

static ssize_t con_read(void *h, void *buf, size_t n) { (void)h; return dbgio_read_buffer((uint8_t *)buf, n); }
static ssize_t con_write(void *h, const void *buf, size_t n) { (void)h; dbgio_write_buffer_xlat((const uint8_t *)buf, n); return n; }
static int con_close(void *h) { (void)h; return 0; }
static int con_fcntl(void *h, int cmd, va_list ap) {
    (void)h; (void)ap;
    if (cmd == F_GETFL) return O_RDWR;
    if (cmd == F_SETFL || cmd == F_GETFD || cmd == F_SETFD) return 0;
    errno = EINVAL; return -1;
}
static int con_fstat(void *h, struct stat *st) {
    (void)h; memset(st, 0, sizeof *st);
    st->st_mode = S_IFCHR | S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH; st->st_blksize = 1;
    return 0;
}
static vfs_handler_t con = { .nmmgr = { { "/pty" }, 0, 0x00010000, 0, NMMGR_TYPE_VFS, NMMGR_LIST_INIT },
    .close = con_close, .read = con_read, .write = con_write, .fcntl = con_fcntl, .fstat = con_fstat };

void fs_pty_init(void) {        /* KOS init, before any other file is open: descriptors 0, 1 and 2 */
    static int done; file_t f;
    if (done || (f = fs_open_handle(&con, &con)) < 0) return;
    done = 1;
    for (int i = STDIN_FILENO; i <= STDERR_FILENO; i++) if (i != f) fs_dup2(f, i);
    if (f > STDERR_FILENO) fs_close(f);
}
void fs_pty_shutdown(void) { }
int fs_pty_create(char *buffer, int maxbuflen, file_t *master, file_t *slave) { (void)buffer; (void)maxbuflen; (void)master; (void)slave; errno = ENOSYS; return -1; }   /* (KOS's pipe.o asks for it; no pipes here) */
