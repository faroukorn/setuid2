/* Benign "license check" library pre-installed on the system, the same way
 * a real licensing shim might ship as /usr/local/lib/liblicense.so. By
 * default it always denies (returns 0). It exists purely so the student's
 * LD_PRELOAD shared library has a weak symbol to interpose on. */
int check_license(void) {
    return 0;
}
