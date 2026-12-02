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

void tandaiSelesai(struct Task tasks[], int taskCount) {
    tugasSelesai(tasks, taskCount, 1);
}

