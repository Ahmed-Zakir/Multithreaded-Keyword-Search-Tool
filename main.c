#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILENAME 256
#define MAX_PATH 1024
#define MAX_LINE 1024

typedef struct {
    char *folder_path;
    char *keyword;
    char (*files)[MAX_FILENAME];
    int start_index;
    int end_index;
    int thread_id;
    int *total_matches;
    pthread_mutex_t *mutex;
} ThreadData;

void search_file(
    const char *folder_path,
    const char *filename,
    const char *keyword,
    int thread_id,
    int *total_matches,
    pthread_mutex_t *mutex
) {
    char full_path[MAX_PATH];
    char line[MAX_LINE];
    int line_number = 0;

    snprintf(full_path, sizeof(full_path), "%s/%s", folder_path, filename);

    FILE *file = fopen(full_path, "r");

    if (file == NULL) {
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;

        if (strstr(line, keyword) != NULL) {
            pthread_mutex_lock(mutex);

            printf("[Thread %d] [%s] Line %d: %s",
                   thread_id, filename, line_number, line);

            if (strlen(line) > 0 && line[strlen(line) - 1] != '\n') {
                printf("\n");
            }

            (*total_matches)++;

            pthread_mutex_unlock(mutex);
        }
    }

    fclose(file);
}

void *thread_search(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    pthread_mutex_lock(data->mutex);
    printf("Thread %d searching files from index %d to %d\n",
           data->thread_id,
           data->start_index,
           data->end_index - 1);
    pthread_mutex_unlock(data->mutex);

    for (int i = data->start_index; i < data->end_index; i++) {
        search_file(
            data->folder_path,
            data->files[i],
            data->keyword,
            data->thread_id,
            data->total_matches,
            data->mutex
        );
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s \"keyword\" ./folder\n", argv[0]);
        return 1;
    }

    char *keyword = argv[1];
    char *folder_path = argv[2];

    DIR *folder = opendir(folder_path);

    if (folder == NULL) {
        perror("Error opening folder");
        return 1;
    }

    char files[MAX_FILES][MAX_FILENAME];
    int file_count = 0;

    struct dirent *entry;

    while ((entry = readdir(folder)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        if (file_count < MAX_FILES) {
            strncpy(files[file_count], entry->d_name, MAX_FILENAME - 1);
            files[file_count][MAX_FILENAME - 1] = '\0';
            file_count++;
        }
    }

    closedir(folder);

    if (file_count == 0) {
        printf("No files found in folder.\n");
        return 0;
    }

    int total_matches = 0;
    pthread_mutex_t mutex;

    pthread_mutex_init(&mutex, NULL);

    printf("Searching for keyword: %s\n", keyword);
    printf("Folder: %s\n", folder_path);
    printf("Total files found: %d\n", file_count);
    printf("-----------------------------\n");

    int mid = (file_count + 1) / 2;

    pthread_t thread1, thread2;

    ThreadData data1 = {
        folder_path,
        keyword,
        files,
        0,
        mid,
        1,
        &total_matches,
        &mutex
    };

    ThreadData data2 = {
        folder_path,
        keyword,
        files,
        mid,
        file_count,
        2,
        &total_matches,
        &mutex
    };

    struct timespec start_time, end_time;

    clock_gettime(CLOCK_MONOTONIC, &start_time);

    pthread_create(&thread1, NULL, thread_search, &data1);
    pthread_create(&thread2, NULL, thread_search, &data2);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    clock_gettime(CLOCK_MONOTONIC, &end_time);

    long seconds = end_time.tv_sec - start_time.tv_sec;
    long nanoseconds = end_time.tv_nsec - start_time.tv_nsec;

    double time_taken_ms = (seconds * 1000.0) + (nanoseconds / 1000000.0);

    printf("-----------------------------\n");
    printf("Total matches : %d\n", total_matches);
    printf("Time taken    : %.2f ms\n", time_taken_ms);

    pthread_mutex_destroy(&mutex);

    return 0;
}
