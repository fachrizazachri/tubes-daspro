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

