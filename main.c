#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <alpm.h>

void print_usage(){
    printf("You can use this utilitiy for managing your current status of the arch packages, setting up auto updates and having an easier way to manage packages \n");
    printf("--help | -h => Help \n");
    printf("--version | -v => Version \n");
}

static int handle_args(int argc, char *argv[])
{
    if (argc == 1) {
        printf("Welcom to pax, your daily package manager helper for arch linux!\n");
        print_usage();
        return EXIT_SUCCESS;
    } else if (argc == 2) {
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            print_usage();
            return EXIT_SUCCESS;
        } else if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
            printf("pax v0.0.1\n");
            return EXIT_SUCCESS;
        } else if(strcmp(argv[1], "list") == 0) {
            alpm_errno_t err;
            alpm_handle_t *handle = alpm_initialize("/", "/var/lib/pacman", &err);

            if (!handle) {
                    fprintf(stderr, "Failed to initialize libalpm: %s\n", alpm_strerror(err));
                    return EXIT_FAILURE;
                }
            alpm_db_t *localdb = alpm_get_localdb(handle);
            if (!localdb) {
                    fprintf(stderr, "Failed to get local database: %s\n", alpm_strerror(alpm_errno(handle)));
                    alpm_release(handle);
                    return EXIT_FAILURE;
                }

            alpm_list_t *pkgcache = alpm_db_get_pkgcache(localdb);
            size_t count = 0;

            for (alpm_list_t *i = pkgcache; i != NULL; i = alpm_list_next(i)) {
                    alpm_pkg_t *pkg = (alpm_pkg_t *)i->data;

                    const char *name = alpm_pkg_get_name(pkg);
                    const char *version = alpm_pkg_get_version(pkg);
                    off_t installed_size = alpm_pkg_get_isize(pkg);

                    printf("%-30s %-20s (%ld bytes)\n", name, version, (long)installed_size);
                    count++;

                }

            printf("package count: %zu", count);

            if(alpm_release(handle) == -1){
                fprintf(stderr, "Failed to release libalpm: %s\n", alpm_strerror(err));
            }
            return EXIT_SUCCESS;
        }
    }


    fprintf(stderr, "Incorrect use of pax, please see to --help to see the usage");
    return EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    return handle_args(argc, argv);
}
