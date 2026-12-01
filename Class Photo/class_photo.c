#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, const char *name, double grade,
                               int year, int month, int day)
{
    struct student *s;

    s = malloc(sizeof(struct student));
    if (s == NULL) {
        exit(1);
    }
    s->birthday = malloc(sizeof(struct date));
    if (s->birthday == NULL) {
        free(s);
        exit(1);
    }

    s->number = number;
    strcpy(s->name, name);
    s->grade = grade;
    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;
    s->next = NULL;

    return s;
}

int main(void)
{
    struct student *head, *second, *third, *fourth;
    struct student *p, *next, *best;
    double total = 0.0;
    int i = 1;

    head = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    second = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    third = create_student(202633333, "Lee", 2.98, 2006, 7, 21);

    fourth = create_student(0, "", 0.0, 0, 0, 0);
    if (scanf("%d %9s %lf", &fourth->number, fourth->name, &fourth->grade) != 3) {
        return 1;
    }
    if (scanf("%d %d %d", &fourth->birthday->year, &fourth->birthday->month,
              &fourth->birthday->day) != 3) {
        return 1;
    }

    head->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = NULL;

    best = head;
    for (p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i, p->number, p->name, p->grade,
               p->birthday->year, p->birthday->month, p->birthday->day);
        total += p->grade;
        if (p->grade > best->grade) {
            best = p;
        }
        i = i + 1;
    }

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", total / 4);
    printf("Best: %s\n", best->name);

    p = head;
    while (p != NULL) {
        next = p->next;
        free(p->birthday);
        free(p);
        p = next;
    }

    return 0;
}
