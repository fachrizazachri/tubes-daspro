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

