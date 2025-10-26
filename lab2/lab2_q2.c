#include <stdio.h>
#include <string.h>
struct dob {
    int day;
    int month;
    int year;
};
struct student_info {
    int roll_no;
    char name[50];
    float CGPA;
    struct dob age;
};
void displayByValue(struct student_info s) {
    printf("\n[Call-by-Value Output]\n");
    printf("Roll No: %d\n", s.roll_no);
    printf("Name: %s\n", s.name);
    printf("CGPA: %.2f\n", s.CGPA);
    printf("Date of Birth: %02d-%02d-%04d\n", s.age.day, s.age.month, s.age.year);
}
void displayByAddress(struct student_info *s) {
    printf("\n[Call-by-Address Output]\n");
    printf("Roll No: %d\n", s->roll_no);
    printf("Name: %s\n", s->name);
    printf("CGPA: %.2f\n", s->CGPA);
    printf("Date of Birth: %02d-%02d-%04d\n", s->age.day, s->age.month, s->age.year);
}

int main() {
    struct student_info student;
    student.roll_no = 101;
    strcpy(student.name, "Harsh Raj");
    student.CGPA = 9.48;
    student.age.day = 15;
    student.age.month = 8;
    student.age.year = 2004;

    displayByValue(student);
    displayByAddress(&student); 

    return 0;
}

