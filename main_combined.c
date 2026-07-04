#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core.h"
#include <time.h>

#ifdef _WIN32
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

void wait_for_enter() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void print_header() {
    printf("=============================================================\n");
    printf("                 UNIVERSITY EXAM SCHEDULER SYSTEM             \n");
    printf("=============================================================\n");
}

void print_exam(const Exam *e) {
    printf("  ID: %-3d | Code: %-10s | Name: %-20s | Students: %d\n",
           e->id, e->code, e->name, e->students);
}

void list_exams(ExamStore *store) {
    printf("\nCurrent Exams:\n");
    printf("-------------------------------------------------------------\n");
    int found = 0;
    for (size_t i = 0; i < store->capacity; ++i) {
        Exam *e = &store->data[i];
        if (e->id != -1) {
            print_exam(e);
            found = 1;
        }
    }
    if (!found) printf("  No exams added yet.\n");
    printf("-------------------------------------------------------------\n");
}

void process_queue(RequestQueue *q, ExamStore *store) {
    Request r;
    int processed = 0;

    while (q_dequeue(q, &r)) {
        processed = 1;
        if (r.type == REQ_INSERT) {
            int id = examstore_insert(store, r.code, r.name, r.students, r.id);
            printf("Inserted exam [%s - %s] with ID %d\n", r.code, r.name, id);
        } else if (r.type == REQ_UPDATE) {
            int *pstud = r.has_students ? &r.students : NULL;
            if (examstore_update(store, r.id, r.code[0] ? r.code : NULL, r.name[0] ? r.name : NULL, pstud))
                printf("Updated exam ID %d successfully.\n", r.id);
            else
                printf("Update failed: Exam ID %d not found.\n", r.id);
        } else if (r.type == REQ_DELETE) {
            if (examstore_delete(store, r.id))
                printf("Deleted exam ID %d.\n", r.id);
            else
                printf("Delete failed: Exam ID %d not found.\n", r.id);
        }
    }

    if (!processed)
        printf("No requests in queue to process.\n");
}

void print_menu(void) {
    print_header();
    printf("1.  Add new exam (enqueue request)\n");
    printf("2.  Update existing exam (enqueue request)\n");
    printf("3.  Delete exam (enqueue request)\n");
    printf("4.  Process all queued requests\n");
    printf("5.  Add conflict between two exam IDs\n");
    printf("6.  Remove exam and related conflicts\n");
    printf("7.  Search exam by ID\n");
    printf("8.  Search exam by CODE\n");
    printf("9.  Update exam immediately (direct)\n");
    printf("10. Display all exams\n");
    printf("11. Show conflict graph\n");
    printf("12. Generate and display exam schedule (Greedy)\n");
    printf("0.  Exit program\n");
    printf("-------------------------------------------------------------\n");
    printf("Enter your choice: ");
}

int main(void) {
    ExamStore store; examstore_init(&store);
    Graph g; graph_init(&g, 8);
    RequestQueue q; q_init(&q);

    while (1) {
        system(CLEAR);
        print_menu();

        int choice;
        if (scanf("%d", &choice) != 1) break;
        if (choice == 0) {
            printf("\nExiting... Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: {
                Request r = {0};
                r.type = REQ_INSERT; r.id = -1;
                printf("\nEnter exam details:\n");
                printf("  Code: "); scanf("%31s", r.code);
                printf("  Name (single word): "); scanf("%63s", r.name);
                printf("  Number of students: "); scanf("%d", &r.students);
                if (q_enqueue(&q, r)) printf("Queued for insertion.\n");
                else printf("Queue is full!\n");
                break;
            }

            case 2: {
                Request r = {0};
                r.type = REQ_UPDATE;
                printf("  Enter exam ID to update: "); scanf("%d", &r.id);
                printf("  New code (or - to keep same): "); scanf("%31s", r.code);
                if (strcmp(r.code, "-") == 0) r.code[0] = '\0';
                printf("  New name (or - to keep same): "); scanf("%63s", r.name);
                if (strcmp(r.name, "-") == 0) r.name[0] = '\0';
                printf("  New student count (-1 to keep same): "); scanf("%d", &r.students);
                r.has_students = (r.students >= 0);
                if (q_enqueue(&q, r)) printf("Queued for update.\n");
                else printf("Queue is full!\n");
                break;
            }

            case 3: {
                Request r = {0};
                r.type = REQ_DELETE;
                printf("  Enter exam ID to delete: "); scanf("%d", &r.id);
                if (q_enqueue(&q, r)) printf("Queued for deletion.\n");
                else printf("Queue is full!\n");
                break;
            }

            case 4:
                printf("\nProcessing queued requests...\n");
                process_queue(&q, &store);
                break;

            case 5: {
                int u, v;
                printf("Enter two exam IDs to mark conflict: ");
                scanf("%d %d", &u, &v);
                graph_add_edge(&g, u, v);
                printf("Conflict added between exams %d and %d.\n", u, v);
                break;
            }

            case 6: {
                int id;
                printf("Enter exam ID to remove: ");
                scanf("%d", &id);
                if (examstore_delete(&store, id)) {
                    graph_remove_vertex(&g, id);
                    printf("Removed exam %d and its conflicts.\n", id);
                } else printf("No such exam.\n");
                break;
            }

            case 7: {
                int id;
                printf("Enter exam ID: ");
                scanf("%d", &id);
                Exam *e = examstore_get(&store, id);
                if (e) { printf("\nExam found:\n"); print_exam(e); }
                else printf("Exam not found.\n");
                break;
            }

            case 8: {
                char code[32];
                printf("Enter exam CODE: ");
                scanf("%31s", code);
                int id = examstore_find_by_code(&store, code);
                if (id >= 0 && store.data[id].id != -1) {
                    printf("\nExam found:\n");
                    print_exam(&store.data[id]);
                } else printf("Exam not found.\n");
                break;
            }

            case 9: {
                int id, students;
                char code[32], name[64];
                printf("Enter exam ID: "); scanf("%d", &id);
                printf("New code (or - to skip): "); scanf("%31s", code);
                printf("New name (or - to skip): "); scanf("%63s", name);
                printf("New students count (-1 to skip): "); scanf("%d", &students);
                int *pstud = (students >= 0) ? &students : NULL;
                if (examstore_update(&store, id,
                    strcmp(code, "-") ? code : NULL,
                    strcmp(name, "-") ? name : NULL,
                    pstud))
                    printf("Updated successfully.\n");
                else
                    printf("Update failed: Exam not found.\n");
                break;
            }

            case 10:
                list_exams(&store);
                break;

            case 11:
                printf("\nConflict Graph:\n");
                graph_print(&g);
                break;

            case 12: {
    int maxn = (int)g.n;
    if (maxn <= 0) {
        printf("No exams to schedule.\n");
        break;
    }

    int *colors = (int*)malloc(maxn * sizeof(int));
    int days = schedule_greedy(&store, &g, colors);

    printf("\nEnter starting date (YYYY MM DD): ");
    int year, month, day;
    scanf("%d %d %d", &year, &month, &day);

    printf("\nExam Schedule Generated: %d day(s) required.\n", days);

    // Create a date structure for manipulation
    struct tm start = {0};
    start.tm_year = year - 1900;
    start.tm_mon = month - 1;
    start.tm_mday = day;

    for (int d = 0; d < days; ++d) {
        // Calculate the date for each exam day
        time_t t = mktime(&start) + (d * 24 * 60 * 60);
        struct tm *curr = localtime(&t);

        printf("\nDay %d (%02d-%02d-%04d):\n",
               d + 1, curr->tm_mday, curr->tm_mon + 1, curr->tm_year + 1900);

        int found = 0;
        for (int i = 0; i < (int)store.capacity; ++i) {
            if (i < (int)g.n && store.data[i].id != -1 && colors[i] == d) {
                printf("  [ID %d | %s | %s]\n",
                       i, store.data[i].code, store.data[i].name);
                found = 1;
            }
        }
        if (!found)
            printf("  (No exams scheduled for this day)\n");
    }

    free(colors);
    break;
}


            default:
                printf("Invalid choice! Please try again.\n");
        }

        wait_for_enter();
    }

    examstore_free(&store);
    graph_free(&g);
    return 0;
}
