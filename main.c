#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TODO 100
#define NAMA_FILE "daftar_tugas.txt"

struct Task {
    int id;
    char detail[100];
    char deadline[100];
    int selesai;
};

int teksSama(const char first[], const char second[]) {
    int i = 0;
    while (first[i] != '\0' && second[i] != '\0') {
        if (first[i] != second[i]) {
            return 0;
        }
        i++;
    }

    return first[i] == second[i];
}

int copyTeks(char destination[], const char source[], int size) {
    int i = 0;
    while (source[i] != '\0' && i < size - 1) {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';

    return source[i] == '\0';
}

void bersihkanTeks(char text[]) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] == '\n' || text[i] == '\r') {
            text[i] = '\0';
            return;
        }
        i++;
    }
}

int bacaBaris(FILE *file, char line[], int size) {
    if (fgets(line, size, file) == NULL) {
        return 0;
    }

    int i = 0;
    while (line[i] != '\0' && line[i] != '\n') {
        i++;
    }

    if (line[i] != '\n') {
        return -1;
    }

    line[i] = '\0';
    if (i > 0 && line[i - 1] == '\r') {
        line[i - 1] = '\0';
    }

    return 1;
}

int convertAngka(const char text[], int *number) {
    int i = 0;
    long value = 0;

    if (text[0] == '\0') {
        return 0;
    }

    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }

        int digit = text[i] - '0';
        if (value > (2147483647L - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        i++;
    }

    *number = (int)value;
    return 1;
}

void loadTask(struct Task tasks[], int *taskCount, int *nextId) {
    FILE *file = fopen(NAMA_FILE, "r");
    if (file == NULL) {
        file = fopen(NAMA_FILE, "w");
        if (file == NULL) {
            printf("Gagal membuat file %s.\n", NAMA_FILE);
            return;
        }
        if (fclose(file) != 0) {
            printf("Gagal menutup file %s.\n", NAMA_FILE);
            return;
        }

        file = fopen(NAMA_FILE, "r");
        if (file == NULL) {
            printf("Gagal membuka file %s.\n", NAMA_FILE);
            return;
        }
    }

    char idLine[32];
    char statusLine[32];
    char detail[100];
    char deadline[100];
    int lineResult;

    while ((lineResult = bacaBaris(file, idLine, sizeof(idLine))) == 1) {
        int id;
        int selesai;
        int detailResult = bacaBaris(file, detail, sizeof(detail));
        int deadlineResult = bacaBaris(file, deadline, sizeof(deadline));
        int statusResult = bacaBaris(file, statusLine, sizeof(statusLine));

        if (!convertAngka(idLine, &id) || id < 1 ||
            detailResult != 1 || deadlineResult != 1 || statusResult != 1 ||
            !convertAngka(statusLine, &selesai) || (selesai != 0 && selesai != 1)) {
            printf("Format file %s tidak valid. Data berikutnya tidak dimuat.\n", NAMA_FILE);
            break;
        }

        if (*taskCount >= MAX_TODO) {
            printf("Daftar tugas melebihi batas %d. Sebagian tugas tidak dimuat.\n", MAX_TODO);
            break;
        }

        tasks[*taskCount].id = id;
        copyTeks(tasks[*taskCount].detail, detail, sizeof(tasks[*taskCount].detail));
        copyTeks(tasks[*taskCount].deadline, deadline, sizeof(tasks[*taskCount].deadline));
        tasks[*taskCount].selesai = selesai;
        (*taskCount)++;

        if (id >= *nextId && id < 2147483647) {
            *nextId = id + 1;
        }
    }

    if (lineResult == -1) {
        printf("Baris dalam file %s terlalu panjang atau tidak lengkap.\n", NAMA_FILE);
    }

    if (fclose(file) != 0) {
        printf("Gagal menutup file %s.\n", NAMA_FILE);
    }
}

int simpanTugas(const struct Task *task) {
    FILE *file = fopen(NAMA_FILE, "a");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk menyimpan tugas.\n", NAMA_FILE);
        return 0;
    }

    int writeResult = fprintf(file, "%d\n%s\n%s\n%d\n",
                              task->id, task->detail, task->deadline, task->selesai);
    int closeResult = fclose(file);
    if (writeResult < 0 || closeResult != 0) {
        printf("Gagal menyimpan tugas ke %s.\n", NAMA_FILE);
        return 0;
    }

    return 1;
}

int simpanSemua(const struct Task tasks[], int taskCount) {
    FILE *file = fopen(NAMA_FILE, "w");
    if (file == NULL) {
        printf("Gagal membuka file %s untuk diperbarui.\n", NAMA_FILE);
        return 0;
    }

    int writeResult = 1;
    for (int i = 0; i < taskCount; i++) {
        if (fprintf(file, "%d\n%s\n%s\n%d\n",
                    tasks[i].id, tasks[i].detail,
                    tasks[i].deadline, tasks[i].selesai) < 0) {
            writeResult = 0;
            break;
        }
    }

    int closeResult = fclose(file);
    if (!writeResult || closeResult != 0) {
        printf("Gagal memperbarui file %s.\n", NAMA_FILE);
        return 0;
    }

    return 1;
}

void tugasSelesai(struct Task tasks[], int taskCount, int selesai) {
    if (taskCount == 0) {
        printf("Belum ada tugas.\n");
        return;
    }

    char idInput[32];
    int id;
    printf("Masukkan ID tugas: ");
    if (fgets(idInput, sizeof(idInput), stdin) == NULL) {
        printf("ID tugas tidak terbaca.\n");
        return;
    }
    bersihkanTeks(idInput);

    if (!convertAngka(idInput, &id)) {
        printf("ID tugas tidak valid.\n");
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].id == id) {
            int previousStatus = tasks[i].selesai;
            tasks[i].selesai = selesai;
            if (!simpanSemua(tasks, taskCount)) {
                tasks[i].selesai = previousStatus;
                return;
            }

            printf("Tugas ID %d ditandai %s.\n", tasks[i].id,
                   selesai ? "selesai" : "belum selesai");
            return;
        }
    }

    printf("Tugas dengan ID %d tidak ditemukan.\n", id);
}

void tambah(struct Task tasks[], int *taskCount, int *nextId) {
    if (*taskCount >= MAX_TODO) {
        printf("Daftar tugas penuh. Maksimal %d tugas.\n", MAX_TODO);
        return;
    }

    struct Task task;
    task.id = *nextId;
    task.selesai = 0;

    printf("Masukkan detail tugas : ");
    if (fgets(task.detail, sizeof(task.detail), stdin) == NULL) {
        printf("Detail tugas tidak terbaca.\n");
        return;
    }
    bersihkanTeks(task.detail);

    printf("Masukkan deadline tugas : ");
    if (fgets(task.deadline, sizeof(task.deadline), stdin) == NULL) {
        printf("Deadline tugas tidak terbaca.\n");
        return;
    }
    bersihkanTeks(task.deadline);

    if (!simpanTugas(&task)) {
        return;
    }

    tasks[*taskCount] = task;
    printf("Tugas ditambahkan dengan ID %d: %s (Deadline: %s)\n",
           task.id, task.detail, task.deadline);

    (*taskCount)++;
    (*nextId)++;
}


void removeTask(struct Task tasks[], int *taskCount) {
    if (*taskCount == 0) {
        printf("Belum ada tugas yang dapat dihapus.\n");
        return;
    }

    char idInput[32];
    int id;
    int posisi = -1;

    printf("Tugas yang ingin dihapus (ID) : ");

    if (fgets(idInput, sizeof(idInput), stdin) == NULL) {
        printf("ID tugas tidak terbaca.\n");
        return;
    }

    bersihkanTeks(idInput);

    if (!convertAngka(idInput, &id)) {
        printf("ID tugas tidak valid.\n");
        return;
    }

    for (int i = 0; i < *taskCount; i++) {
        if (tasks[i].id == id) {
            posisi = i;
            break;
        }
    }

    if (posisi == -1) {
        printf("Tugas dengan ID %d tidak ditemukan.\n", id);
        return;
    }

    struct Task tugasDihapus = tasks[posisi];

    for (int i = posisi; i < *taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }

    (*taskCount)--;

    if (!simpanSemua(tasks, *taskCount)) {

    
        for (int i = *taskCount; i > posisi; i--) {
            tasks[i] = tasks[i - 1];
        }

        tasks[posisi] = tugasDihapus;
        (*taskCount)++;

        printf("Penghapusan tugas dibatalkan.\n");
        return;
    }

    printf("Tugas dengan ID %d berhasil dihapus.\n", id);
}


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
            if (taskCount == 0) {
                printf("Belum ada tugas.\n");
            }
            else {
                for (int i = 0; i < taskCount; i++) {
                    printf("%3d. %s%s (Deadline: %s)\n",
                           tasks[i].id, tasks[i].selesai ? "[SELESAI] " : "",
                           tasks[i].detail, tasks[i].deadline);
                }
            }
        }
        else if (teksSama(command, "complete")) {
            tugasSelesai(tasks, taskCount, 1);
        }
        else if (teksSama(command, "incomplete")) {
            tugasSelesai(tasks, taskCount, 0);
        }
        else {
            printf("Perintah tidak dikenal.\n");
        }
    }

    printf("Bye!\n");
    return 0;
}
