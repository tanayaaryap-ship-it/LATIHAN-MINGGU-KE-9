/* PROGRAM DataStudent */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
/* all names that are used globally declared here */
#include <stdio.h>
#include <conio.h>
#include <string.h>
#define NMAX 100
typedef struct {
    int id;
    char name[25];
    float grade;
} Student;

typedef Student StudentTab[NMAX+1];
typedef char String[255];

/* procedure and function prototypes declared here */
void copyStudentFileToArray(String namaFile, StudentTab students,int *n);
void printStudents(StudentTab student, int n);
void ratarataStudents(StudentTab student, int n);

int main() {
    /* DECLARATION: */
    Student aStudent;    //untuk menampung sementara
    FILE *studentFile;
    StudentTab students; //array
    int n = 0;
    String filename;    //filename: "StudentFile.dat"

    /* ALGORITHM: */        //untuk buat data siswa
    strcpy(filename, "student.dat");
    studentFile = fopen("student.dat", "wb");

    if (studentFile == NULL) {
        printf("Error: Tidak bisa Membuat File \n");
        return 1;
    }

    printf("Input Student ID (9999) untuk stop: "); scanf("%d", &aStudent.id);
    while (aStudent.id != 9999) {
        printf("Name = "); scanf(" %[^\n]s", &aStudent.name);
        printf("Grade = "); scanf("%f", &aStudent.grade);
        fwrite(&aStudent, sizeof(aStudent), 1, studentFile);
        printf("Input Student ID (9999) untuk stop: "); scanf("%d", &aStudent.id);
    }
    fclose(studentFile);
    printf("\n === Data Berhasil disimpan === \n");

    // Menampilkan semua data dlam file
    copyStudentFileToArray(filename, students, &n);
    printf("\n --- Lihat Data Mahasiswa --- \n");
    printStudents(students, n);

    printf("\n --- Menghitung Rata - Rata Grade Mahasiswa --- \n");
    ratarataStudents(students, n);

    return 0;
}

void printStudents(StudentTab students, int n) {
    // DECLARATION
    int i;      // index array

    // ALGORITHM
    if ( n == 0 ) {
        printf("Tidak ada data mahasiswa \n");
        return;
    }
    for (i = 1; i <= n; i++) {
        printf("\tID: %d\n", students[i].id);
        printf("\tName: %s\n", students[i].name);
        printf("\tGrade: %.2f\n", students[i].grade);
    }
}

void copyStudentFileToArray(String namaFile, StudentTab students,int *n) {
    // DECLARATION
    FILE *studentFile;
    Student studentRec;
    int i;      // index array

    // ALGORITHM
    studentFile = fopen(namaFile, "rb");
    if (studentFile == NULL) {
        printf("Error: File student.dat tidak ditemukan \n");
        *n = 0;
        return;
    }
    i = 0;
    while (fread(&studentRec, sizeof(studentRec), 1, studentFile) == 1) {
        i = i + 1;
        students[i] = studentRec;
    }
    fclose(studentFile);
    *n = i;
}

void ratarataStudents(StudentTab student, int n) {
    // DECLARATION
    float totalGrade = 0;
    int i;

    // ALGORITHM
    if ( n == 0 ) {
        printf("Tidak ada data mahasiswa \n");
    }
    for (i = 1; i <= n; i++) {
        totalGrade += student[i].grade;
    }
    float averageGrade = totalGrade / n;
    printf("Rata-Rata grade 3 Mahasiswa adalah: %.2f", averageGrade);
}