#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

static void printStudentsSimple(const Student students[], int n) {
    for (int i = 0; i < n; i++) {
        // dung format giong de bai: id name age gpa
        printf("%d %s %d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

static void trimInPlace(char *s) {
    if (!s) return;

    // trim left
    int start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start > 0) memmove(s, s + start, strlen(s + start) + 1);

    // trim right
    int end = (int)strlen(s);
    while (end > 0 && isspace((unsigned char)s[end - 1])) end--;
    s[end] = '\0';
}

// Doc file students.txt (dang bang) vao mang students[], tra ve so luong doc duoc
static int readStudentsFromFile(const char *path, Student students[], int maxN) {
    FILE *f = fopen(path, "r");
    if (!f) return -1;

    char line[256];
    int n = 0;

    while (fgets(line, (int)sizeof(line), f)) {
        Student s;
        char nameBuf[100] = {0};

        // Bo qua dong trong / chi co whitespace
        char tmp[256];
        strncpy(tmp, line, sizeof(tmp) - 1);
        tmp[sizeof(tmp) - 1] = '\0';
        trimInPlace(tmp);
        if (tmp[0] == '\0') continue;

        int matched = 0;
        if (tmp[0] == '|') {
            // Dinh dang dong du lieu dang bang:
            // | <id> | <name> | <age> | <gpa> |
            matched = sscanf(tmp, "| %d | %99[^|] | %d | %f |",
                             &s.id, nameBuf, &s.age, &s.gpa);
        } else {
            // Dinh dang don gian: <id> <name> <age> <gpa>
            // (gia su ten khong co dau cach)
            matched = sscanf(tmp, "%d %99s %d %f",
                             &s.id, nameBuf, &s.age, &s.gpa);
        }
        if (matched != 4) continue;

        trimInPlace(nameBuf);
        strncpy(s.name, nameBuf, sizeof(s.name) - 1);
        s.name[sizeof(s.name) - 1] = '\0';

        if (n < maxN) {
            students[n++] = s;
        } else {
            break;
        }
    }

    fclose(f);
    return n;
}

int main(void) {
    const int MAX = 100;
    Student students[MAX];

    const char *candidates[] = {
        "students.txt",
        ".\\students.txt",
        "..\\students.txt",
    };

    int n = -1;
    const char *openedPath = NULL;
    for (int i = 0; i < (int)(sizeof(candidates) / sizeof(candidates[0])); i++) {
        n = readStudentsFromFile(candidates[i], students, MAX);
        if (n >= 0) {
            openedPath = candidates[i];
            break;
        }
    }

    if (n < 0) {
        printf("Khong the mo file students.txt de doc.\n");
        printf("Hay dat students.txt cung thu muc voi file .exe, hoac o thu muc cha (..\\students.txt).\n");
        return 0;
    }

    (void)openedPath;
    printf("Danh sach doc tu file:\n");
    printStudentsSimple(students, n);
    return 0;
}
