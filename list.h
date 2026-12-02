void tampilkanTugas(const struct Task tasks[], int taskCount) {
    if (taskCount == 0) {
        printf("Belum ada tugas.\n");
        return;
    }

    for (int i = 0; i < taskCount; i++) {
        printf("(%3d) %s%s (Deadline: %s)\n",
               tasks[i].id, tasks[i].selesai ? "[SELESAI] " : "",
               tasks[i].detail, tasks[i].deadline);
    }
}

