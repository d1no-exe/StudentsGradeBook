#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define MAX_GRADES 100
void waitForY(void);


typedef struct
{
	char name[50];
	int grades[100];
	int gradeCount;
} Student;



void inputNewGrades(Student *s)
{
	int grade;
	
	system("cls");

	printf("\t\tPage used to input grades\n\n");

	printf("Here you can input your grades:\n");
	printf("Grades can have values between 1-5. \nOnce you are finished with inputing grades input 111.\n");
	do
	{
		printf("...");
		scanf_s("%d", &grade);

		if (grade == 111)
			break;

		if (grade >= 1 && grade <= 5)
		{
			s->grades[s->gradeCount] = grade;
			s->gradeCount++;
		}
		else
			printf("Invalid grade. Try again:\n");

	} while (1);

	waitForY();
}


void previewOfGrades(const Student *s)
{
	int sum = 0, i = 0;
	
	system("cls");

	printf("\t\tPage used to preview grades\n\n");

	//Preview of all grades in the database
	for (i = 0; i < s->gradeCount; i++)
	{
		printf("%d. - %d\n",i+1, s->grades[i]);
		sum = sum + s->grades[i];
	}

	//If there are any grades the average will be calculated
	if (s->gradeCount != 0)
		printf("Average grade: %.2f\n\n", (float)sum / s->gradeCount);
	else
		printf("There are no grades in the grade book.\n\n");

	waitForY();
}



void waitForY()
{
	char userInput;

	printf("Input Y to go back to the home screen:");
	do
	{
		printf("...");
		scanf_s(" %c", &userInput, 1);

		if (userInput == 'Y' || userInput == 'y')
			return;
	} while (1);
}



int main()
{
	int userInput;
	//	allGrades[MAX_GRADES],
	//	numOfGrades = 0;
	Student student = {0};

	//Outer do-while loop, used to navigate through the program
	do
	{
		system("cls");

		printf("\t\tWelcome to students grade book!\n\n");

		printf("Please select one of the actions bellow:");
		printf("\n\t0 - exit program; \n\t1 - add new grades; \n\t2 - list grades and calculate the average; \n");

		//User selection
		do
		{
			printf("...");
			scanf_s("%d", &userInput);

			if (userInput >= 0 && userInput <= 2)
				break;
			else
				printf("Invalid input. Try again:\n");
		} while (1);

		//Calling different functions based on the user input
		if (userInput == 0)
			break;
		else if (userInput == 1)
			inputNewGrades(&student);
		else if (userInput == 2)
			previewOfGrades(&student);

	} while (1);
	
	return 0;
}