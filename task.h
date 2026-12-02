#include <stdio.h>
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

int copyTeks(char destination[], const char source[], int size) {
    int i = 0;
    while (source[i] != '\0' && i < size - 1) {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';

    return source[i] == '\0';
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

