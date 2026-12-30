#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

int allGrades[100],
	numOfGrades = 0;



void inputNewGrades()
{
	int grade;
	char temp;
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
			allGrades[numOfGrades] = grade;
			numOfGrades++;
		}
		else
			printf("Invalid grade. Try again:\n");

	} while (1);

	printf("Input Y to go back to the home screen:");
	do
	{
		printf("...");
		scanf_s(" %c", &temp);

		if (temp == 'Y' || temp == 'y')
			break;
	} while (1);
}


void previewOfGrades()
{
	int sum = 0, i = 0;
	char temp;
	system("cls");

	printf("\t\tPage used to preview grades\n\n");
	for (i = 0; i < numOfGrades; i++)
	{
		printf("%d. - %d\n",i+1, allGrades[i]);
		sum = sum + allGrades[i];
	}

	printf("Average grade: %.2f\n", (float)sum / i);

	printf("Input Y to go back to the home screen:");
	do
	{
		printf("...");
		scanf_s(" %c", &temp);

		if (temp == 'Y' || temp == 'y')
			break;
	} while (1);
}



int main()
{
	int temp;

	startingPoint:
	system("cls");

	printf("\t\tWelcome to students grade book!\n\n");

	printf("Please select one of the actions bellow:");
	printf("\n\t1 - add new grades; \n\t2 - list grades and calculate the average; \n");
	do
	{
		printf("...");
		scanf_s("%d", &temp);

		if (temp >= 1 && temp <= 2)
			break;
		else
			printf("Invalid input. Try again:\n");
	} while (1);



	if (temp == 1)
		inputNewGrades();
	else if (temp == 2)
		previewOfGrades();

	goto startingPoint;

	return 0;
}