#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 50000 
#define MAX_LEN 21

typedef struct {
    char str[MAX_LEN];
    int original_index;
} Element;

long long compare_count = 0;
long long swap_count = 0;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
    swap_count++;
}

void generate_random_strings(Element* arr) {
    for (int i = 0; i < N; i++) {
        int len = rand() % 20 + 1;
        for (int j = 0; j < len; j++) {
            arr[i].str[j] = 'a' + (rand() % 26);
        }
        arr[i].str[len] = '\0';
        arr[i].original_index = i;
    }
}

void copy_array(Element* dest, Element* src) {
    for (int i = 0; i < N; i++) {
        dest[i] = src[i];
    }
}

const char* check_stability(Element* arr) {
    for (int i = 0; i < N - 1; i++) {
        if (strcmp(arr[i].str, arr[i + 1].str) == 0) {
            if (arr[i].original_index > arr[i + 1].original_index) {
                return "NO";
            }
        }
    }
    return "YES";
}

void save_to_file(const char* filename, Element* arr) {
    FILE* fp = fopen(filename, "w");
    if (fp != NULL) {
        for (int i = 0; i < N; i++) {
            fprintf(fp, "%s\n", arr[i].str);
        }
        fclose(fp);
    }
}

void bubble_sort(Element list[], int n) {
    for (int i = n - 1; i > 0; i--) {
        for (int j = 0; j < i; j++) {
            compare_count++;
            if (strcmp(list[j].str, list[j + 1].str) > 0) {
                swap(&list[j], &list[j + 1]);
            }
        }
    }
}

void insertion_sort(Element list[], int n) {
    for (int i = 1; i < n; i++) {
        Element key = list[i];
        int j = i - 1;
        compare_count++; 
        while (j >= 0 && strcmp(list[j].str, key.str) > 0) {
            list[j + 1] = list[j];
            swap_count++; 
            j--;
            if (j >= 0) compare_count++; 
        }
        list[j + 1] = key;
        swap_count++;
    }
}

int partition(Element list[], int left, int right) {
    Element pivot = list[right]; 
    int i = left - 1;
    
    for (int j = left; j < right; j++) {
        compare_count++;
        if (strcmp(list[j].str, pivot.str) <= 0) {
            i++;
            swap(&list[i], &list[j]);
        }
    }
    swap(&list[i + 1], &list[right]);
    return i + 1;
}

void quick_sort(Element list[], int left, int right) {
    if (left < right) {
        int q = partition(list, left, right);
        quick_sort(list, left, q - 1);
        quick_sort(list, q + 1, right);
    }
}

Element sorted[N]; 
void merge(Element list[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left, l;
    
    while (i <= mid && j <= right) {
        compare_count++;
        if (strcmp(list[i].str, list[j].str) < 0) {
            sorted[k++] = list[i++];
        } else {
            sorted[k++] = list[j++];
        }
        swap_count++; 
    }
    if (i > mid) {
        for (l = j; l <= right; l++) {
            sorted[k++] = list[l];
            swap_count++;
        }
    } else {
        for (l = i; l <= mid; l++) {
            sorted[k++] = list[l];
            swap_count++;
        }
    }
    for (l = left; l <= right; l++) {
        list[l] = sorted[l];
        swap_count++;
    }
}
void merge_sort(Element list[], int left, int right) {
    int mid;
    if (left < right) {
        mid = (left + right) / 2;         
        merge_sort(list, left, mid);      
        merge_sort(list, mid + 1, right); 
        merge(list, left, mid, right);    
    }
}

void heapify(Element list[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        compare_count++;
        if (strcmp(list[left].str, list[largest].str) > 0)
            largest = left;
    }
    if (right < n) {
        compare_count++;
        if (strcmp(list[right].str, list[largest].str) > 0)
            largest = right;
    }
    if (largest != i) {
        swap(&list[i], &list[largest]);
        heapify(list, n, largest);
    }
}

void heap_sort(Element list[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(list, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        swap(&list[0], &list[i]);
        heapify(list, i, 0);
    }
}

typedef struct {
    char name[20];
    double time;
    long long compare;
    long long swap;
    const char* stable;
} SortResult;

int main() {
    srand((unsigned int)time(NULL));

    Element* original_data=(Element*)malloc(sizeof(Element)*N);
    Element* test_data=(Element*)malloc(sizeof(Element)*N);

    SortResult results[5];

    printf("Number of Instances: %d\n", N);

    clock_t start, end;
    generate_random_strings(original_data);

    printf("=> Starting - Bubble Sort\n");
    
    copy_array(test_data, original_data);
    compare_count = 0; 
    swap_count = 0;
    
    start = clock();
    bubble_sort(test_data, N);
    end = clock();
    
    printf("=> Finished\n");
    save_to_file("bubble_sort.out", test_data);
    printf("=> Created - buble_sort.out\n");
    
    strcpy(results[0].name, "Bubble Sort");
    results[0].time = ((double)(end-start)) / CLOCKS_PER_SEC;
    results[0].compare = compare_count;
    results[0].swap = swap_count;
    results[0].stable = check_stability(test_data);

    printf("=> Starting - Insert Sort\n");
    
    copy_array(test_data, original_data);
    compare_count = 0; 
    swap_count = 0;
    
    start = clock();
    insertion_sort(test_data, N);
    end = clock();
    
    printf("=> Finished\n");
    save_to_file("insert_sort.out", test_data);
    printf("=> Created - insert_sort.out\n");
    
    strcpy(results[1].name, "Insert Sort");
    results[1].time = ((double)(end - start)) / CLOCKS_PER_SEC;
    results[1].compare = compare_count;
    results[1].swap = swap_count;
    results[1].stable = check_stability(test_data);

    printf("=> Starting - Quick Sort\n");
    
    copy_array(test_data, original_data);
    compare_count = 0; 
    swap_count = 0;
    
    start = clock();
    quick_sort(test_data, 0, N-1);
    end = clock();
    
    printf("=> Finished\n");
    save_to_file("quick_sort.out", test_data);
    printf("=> Created - quick_sort.out\n");
    
    strcpy(results[2].name, "Quick Sort");
    results[2].time = ((double)(end-start)) / CLOCKS_PER_SEC;
    results[2].compare = compare_count;
    results[2].swap = swap_count;
    results[2].stable = check_stability(test_data);

    printf("=> Starting - Merge Sort\n");
    
    copy_array(test_data, original_data);
    compare_count = 0; 
    swap_count = 0;
    
    start = clock();
    merge_sort(test_data, 0, N-1);
    end = clock();
    
    printf("=> Finished\n");
    save_to_file("merge_sort.out", test_data);
    printf("=> Created - merge_sort.out\n");
    
    strcpy(results[3].name, "Merge Sort");
    results[3].time = ((double)(end - start)) / CLOCKS_PER_SEC;
    results[3].compare = compare_count;
    results[3].swap = swap_count;
    results[3].stable = check_stability(test_data);

    printf("=> Starting - Heap Sort\n");
    
    copy_array(test_data, original_data);
    compare_count = 0; 
    swap_count = 0;
    
    start = clock();
    heap_sort(test_data, N);
    end = clock();
    
    printf("=> Finished\n");
    save_to_file("heap_sort.out", test_data);
    printf("=> Created - heap_sort.out\n");
    
    strcpy(results[4].name, "Heap Sort");
    results[4].time = ((double)(end - start)) / CLOCKS_PER_SEC;
    results[4].compare = compare_count;
    results[4].swap = swap_count;
    results[4].stable = check_stability(test_data);

    printf("==== Sorting Result Summary ===\n");
    printf("%-15s | %-10s | %-15s | %-15s | %-10s\n", "Algorithm", "Time(s)", "Compare", "Swap", "Stable");
    printf("----------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < 5; i++) {
        printf("%-15s | %-10.3f | %-15lld | %-15lld | %-10s\n", 
               results[i].name, results[i].time, results[i].compare, results[i].swap, results[i].stable);
    }

    free(original_data);
    free(test_data);

    return 0;
}