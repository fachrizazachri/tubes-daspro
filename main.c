#include <stdio.h>
#include <stdlib.h>

#include "task.h"
#include "add.h"
#include "remove.h"
#include "list.h"
#include "complete.h"
#include "incomplete.h"

int main() {
    char command[100];
    struct Task tasks[MAX_TODO];
    int taskCount = 0;
    int nextId = 1;

    loadTask(tasks, &taskCount, &nextId);

    system("cls");

    printf("%60s\n", "\t To-Do List");
    printf("===================================================================================================================\n");
    printf("To-do list memiliki beberapa fitur yang dapat membantu Anda mengatur tugas. Beberapa fitur yang dapat digunakan:\n");
    printf("===================================================================================================================\n");
    printf("  add\t\t: Menambahkan tugas baru ke dalam daftar.\n");
    printf("  remove\t: Menghapus tugas dari daftar.\n");
    printf("  list\t\t: Menampilkan semua tugas yang ada dalam daftar.\n");
    printf("  complete\t: Menandai tugas sebagai selesai.\n");
    printf("  incomplete\t: Menandai tugas sebagai belum selesai.\n");
    printf("  exit\t\t: Keluar dari aplikasi.\n");
    printf("===================================================================================================================\n");
    printf("%60s\n", "Selamat menggunakan!");
    printf("===================================================================================================================\n");

    while (1) {
        printf("[to-do] ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        bersihkanTeks(command);

        if (teksSama(command, "exit")) {
            break;
        }
        else if (teksSama(command, "add")) {
            tambah(tasks, &taskCount, &nextId);
        }
        else if (teksSama(command, "remove")) {
            removeTask(tasks, &taskCount);
        }
        else if (teksSama(command, "list")) {
            tampilkanTugas(tasks, taskCount);
        }
        else if (teksSama(command, "complete")) {
            tandaiSelesai(tasks, taskCount);
        }
        else if (teksSama(command, "incomplete")) {
            tandaiBelumSelesai(tasks, taskCount);
        }
        else {
            printf("Perintah tidak dikenal.\n");
        }
    }

    printf("Bye!\n");
    return 0;
}
