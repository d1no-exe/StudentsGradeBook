#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_STUDENTS 30
#define MAX_GRADES 100
#define NAME_LENGTH 50
#define ID_LENGTH 20


typedef struct
{
	char name[NAME_LENGTH];
	char ID[ID_LENGTH];
	int grades[MAX_GRADES];
	int gradeCount;
} Student;

// Prototypes: tell the compiler which functions exist
void readLine(char text[], int size);
int readInt(void);
void waitForY(void);
int findStudent(const Student students[], int studentCount, const char ID[]);
void addNewStudent(Student students[], int* studentCount);
void chooseStudent(Student* s);
void inputNewGrades(Student* s);
void previewOfGrades(const Student* s);


// Reads one whole line of text (spaces included)
void readLine(char text[], int size)
{
	if (fgets(text, size, stdin) == NULL)
		exit(0);

	size_t length = strcspn(text, "\n");

	if (text[length] == '\n')
		text[length] = '\0';	// remove the Enter
	else
	{
		int c;					// line was too long, throw away the rest
		while ((c = getchar()) != '\n' && c != EOF);
	}
}


// Keeps asking until the user types a number
int readInt(void)
{
	char line[50];
	int value;

	while (1)
	{
		printf("...");
		readLine(line, sizeof(line));

		if (sscanf_s(line, "%d", &value) == 1)
			return value;

		printf("Please enter a number.\n");
	}
}


void waitForY(void)
{
	char line[10];

	printf("Input Y to go back:");
	do
	{
		printf("...");
		readLine(line, sizeof(line));
	} while (line[0] != 'Y' && line[0] != 'y');
}


// Returns the position of the student in the array, or -1 if not found
int findStudent(const Student students[], int studentCount, const char ID[])
{
	for (int i = 0; i < studentCount; i++)
	{
		if (strcmp(students[i].ID, ID) == 0)
			return i;
	}
	return -1;
}


void addNewStudent(Student students[], int* studentCount)
{
	system("cls");
	printf("\t\tPage used to add new students\n\n");

	if (*studentCount >= MAX_STUDENTS)
	{
		printf("The grade book is full.\n");
		waitForY();
		return;
	}

	Student newStudent = { 0 };

	printf("Student name: ");
	readLine(newStudent.name, NAME_LENGTH);
	printf("Student ID: ");
	readLine(newStudent.ID, ID_LENGTH);

	if (newStudent.name[0] == '\0' || newStudent.ID[0] == '\0')
		printf("Name and ID can't be empty.\n");
	else if (findStudent(students, *studentCount, newStudent.ID) != -1)
		printf("A student with that ID already exists.\n");
	else
	{
		students[*studentCount] = newStudent;
		(*studentCount)++;
		printf("Student added.\n");
	}

	waitForY();
}


void chooseStudent(Student* s)
{
	int choice;

	do
	{
		system("cls");
		printf("Student: %s (ID: %s)\n", s->name, s->ID);
		printf("\n\t0 - go back; \n\t1 - add new grades; \n\t2 - list grades and calculate the average; \n");

		choice = readInt();

		if (choice == 1)
			inputNewGrades(s);		// s is already a pointer, so no &
		else if (choice == 2)
			previewOfGrades(s);

	} while (choice != 0);
}


void inputNewGrades(Student* s)
{
	int grade;

	system("cls");
	printf("\t\tPage used to input grades\n\n");
	printf("Grades can have values between 1-5.\nOnce you are finished input 111.\n");

	while (s->gradeCount < MAX_GRADES)
	{
		grade = readInt();

		if (grade == 111)
			break;

		if (grade >= 1 && grade <= 5)
		{
			s->grades[s->gradeCount] = grade;
			s->gradeCount++;
		}
		else
			printf("Invalid grade. Try again:\n");
	}

	if (s->gradeCount >= MAX_GRADES)
		printf("This student can't have more grades.\n");

	waitForY();
}


void previewOfGrades(const Student* s)
{
	int sum = 0;

	system("cls");
	printf("\t\tGrades of %s\n\n", s->name);

	for (int i = 0; i < s->gradeCount; i++)
	{
		printf("%d. - %d\n", i + 1, s->grades[i]);
		sum = sum + s->grades[i];
	}

	if (s->gradeCount != 0)
		printf("Average grade: %.2f\n\n", (float)sum / s->gradeCount);
	else
		printf("There are no grades in the grade book.\n\n");

	waitForY();
}


int main(void)
{
	Student students[MAX_STUDENTS] = { 0 };
	int studentCount = 0;
	int choice;

	do
	{
		system("cls");
		printf("\t\tWelcome to students grade book!\n\n");
		printf("Please select one of the actions below:");
		printf("\n\t0 - exit program; \n\t1 - add new student; \n\t2 - choose a student; \n");

		choice = readInt();

		if (choice == 1)
			addNewStudent(students, &studentCount);
		else if (choice == 2)
		{
			char ID[ID_LENGTH];

			printf("Student ID: ");
			readLine(ID, ID_LENGTH);

			int position = findStudent(students, studentCount, ID);

			if (position != -1)
				chooseStudent(&students[position]);
			else
			{
				printf("No student with that ID.\n");
				waitForY();
			}
		}

	} while (choice != 0);

	return 0;
}