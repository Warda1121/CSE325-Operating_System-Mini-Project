#include <stdio.h>
#include <stdlib.h>

int first_in_first_out(int size_of_frame, int references_of_pages[], int reference_no) {
    int fault = 0;
    int frames[size_of_frame];
    int frames_idx= 0;

    for (int i = 0; i < size_of_frame; i++) {
        frames[i] = -1;
    }

    for (int i = 0; i < reference_no; i++) {
        int page = references_of_pages[i];
        int page_found = 0;

        for (int j = 0; j < size_of_frame; j++) {
            if (frames[j] == page) {
                page_found = 1;
                break;
            }
        }

        if (!page_found) {
            frames[frames_idx] = page;
            frames_idx= (frames_idx+ 1) % size_of_frame;
            fault++;
        }
    }

    return fault;
}

int least_recently_used(int size_of_frame, int references_of_pages[], int reference_no) {
    int fault = 0;
    int frames[size_of_frame];
    int page_index[size_of_frame];

    for (int i = 0; i < size_of_frame; i++) {
        frames[i] = -1;
        page_index[i] = -1;
    }

    for (int i = 0; i < reference_no; i++) {
        int page = references_of_pages[i];
        int page_found = 0;

        for (int j = 0; j < size_of_frame; j++) {
            if (frames[j] == page) {
                page_found = 1;
                page_index[j] = i;
                break;
            }
        }

        if (!page_found) {
            int replace_index = 0;

            for (int j = 1; j < size_of_frame; j++) {
                if (page_index[j] < page_index[replace_index]) {
                    replace_index = j;
                }
            }

            frames[replace_index] = page;
            page_index[replace_index] = i;
            fault++;
        }
    }

    return fault;
}


int optimal(int size_of_frame, int references_of_pages[], int reference_no) {
    int fault = 0;
    int frames[size_of_frame];

    for (int i = 0; i < size_of_frame; i++) {
        frames[i] = -1;
    }

    for (int i = 0; i < reference_no; i++) {
        int page = references_of_pages[i];
        int page_found = 0;

        for (int j = 0; j < size_of_frame; j++) {
            if (frames[j] == page) {
                page_found = 1;
                break;
            }
        }

        if (!page_found) {
            int future_references[reference_no];
            int farthest_index = -1;
            int replace_index = -1;

            for (int j = 0; j < size_of_frame; j++) {
                int frame_page = frames[j];
                int next_reference_index = -1;

                for (int k = i + 1; k < reference_no; k++) {
                    if (references_of_pages[k] == frame_page) {
                        next_reference_index = k;
                        break;
                    }
                }

                if (next_reference_index == -1) {
                    replace_index = j;
                    break;
                }

                if (next_reference_index > farthest_index) {
                    farthest_index = next_reference_index;
                    replace_index = j;
                }
            }

            frames[replace_index] = page;
            fault++;
        }
    }

    return fault;
}

int main() {
    int size_of_frame, reference_no;

    printf("Enter the number of frames: ");
    scanf("%d", &size_of_frame);

    printf("Enter the number of page references: ");
    scanf("%d", &reference_no);

    int references_of_pages[reference_no];

    printf("Enter the page reference string : ");
    for (int i = 0; i < reference_no; i++) {
        scanf("%d", &references_of_pages[i]);
    }

    int choice;

    do {
        printf("\nPage Replacement Algorithms:\n");
        printf("1. FIRST IN FIRST OUT (FIFO)\n");
        printf("2. LEAST RECENTLY USED(LRU)\n");
        printf("3. Optimal\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFIFO Page Faults: %d\n", first_in_first_out(size_of_frame, references_of_pages, reference_no));
                break;
            case 2:
                printf("\nLRU Page Faults: %d\n", least_recently_used(size_of_frame, references_of_pages, reference_no));
                break;
            case 3:
                printf("\nOptimal Page Faults: %d\n", optimal(size_of_frame, references_of_pages, reference_no));
                break;
            case 4:
                printf("\nExiting...\n");
                break;
            default:
                printf("Wrong Choice.\n");
        }
    } while (choice != 4);

    return 0;
}
