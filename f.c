//Преобразовать двумерный массив таким образом, чтобы сначала располагались все элементы в
//столбце, отличающиеся от максимального элемента более чем на 20 %, а потом — все остальные.
#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>


// заполнение массива 

int inputArray(int* mat, int rows, int cols, int choice) {
	int i, j;
	if (choice == 1) {
		for (i = 0; i < rows; i++) {
			for (j = 0; j < cols; j++) {
				scanf_s("%d", &mat[i * cols + j]);
			
			}
		}
	}
	else {
		
		for (i = 0; i < rows; i++) {
			for (j = 0; j < cols; j++) {
				mat[i * cols + j] = rand();
			}
		}
	}
	return 0;
}


// нахождение максимального элемента в каждом столбце (только вычисление)
void findColumnMax(int* mat, int rows, int cols, int max[]) {
	int i, j;
	for (j = 0; j < cols; j++) {
		int current_max = mat[0 * cols + j];
		for (i = 1; i < rows; i++) {
			if (mat[i * cols + j] > current_max) {
				current_max = mat[i * cols + j];
			}
		}
		max[j] = current_max;
	}
}



int buildTransformed(int* mat, int rows, int cols, int max[], int* mat2) {
	int i, j, pos;

	for (j = 0; j < cols; j++) {
		pos = 0;                                

		for (i = 0; i < rows; i++) {            // 1) элементы, меньше макс. более чем на 20%
			if ((long long)mat[i * cols + j] * 10 < (long long)max[j] * 8) {
				mat2[pos * cols + j] = mat[i * cols + j];
				pos++;
			}
		}

		for (i = 0; i < rows; i++) {            // 2) максимальный элемент(ы) столбца
			if (mat[i * cols + j] == max[j]) {
				mat2[pos * cols + j] = mat[i * cols + j];
				pos++;
			}
		}

		for (i = 0; i < rows; i++) {            // 3) остальные 
			if ((long long)mat[i * cols + j] * 10 >= (long long)max[j] * 8 &&
				mat[i * cols + j] != max[j]) {
				mat2[pos * cols + j] = mat[i * cols + j];
				pos++;
			}
		}
	}
	return rows * cols;   
}

int main() {
	setlocale(LC_ALL, ".UTF8");
	int rows, cols, i, j, c, k, choice, res, res_c, res_r, status;
	int* mat;      //исходный массив 
	int* mat2;     //преобразованный массив 
	int* max;      //максимумы столбцов

	printf("*************************************************************************************\n");
	printf("*                                                                                   *\n");
	printf("*    Курсовой проект по дисциплине: Основы программирования и алгоритмизации        *\n");
	printf("*                  Тема: Реализация динамического многомерного массива              *\n");
	printf("*                        Выполнил: Балнов А.А., группа бОТИ-262                     *\n");
	printf("*                                                                                   *\n");
	printf("*************************************************************************************\n");
	printf("\n\n");

	printf("*Программа преобразует двумерный массив таким образом, чтобы сначала располагались все элементы встолбце,\nотличающиеся от максимального элемента более чем на 20%, а потом — все остальные.\n\n");

	do {
		printf("Введите колличество строк: \n");
		scanf_s("%d", &rows); 

		printf("Введите колличество столбцов: \n");
		scanf_s("%d", &cols); 

		// память выделяется только в main
		mat = (int*)malloc(rows * cols * sizeof(int));
		if (mat == NULL) { 
			puts("error"); 
			return 1;
		}

		mat2 = (int*)malloc(rows * cols * sizeof(int));
		if (mat2 == NULL) { 
			puts("error"); 
			free(mat); 
			return -1; 
		}

		max = (int*)malloc(cols * sizeof(int));
		if (max == NULL) { 
			puts("error"); 
			free(mat); 
			free(mat2);
			return -1; 
		}
		srand(time(NULL));
		printf("\nКак вы хотите заполнить массив: \n1 - Вручную\n2 - Случайным образом\n3 - Взять данные из файла\n");
		scanf_s("%d", &choice);

		status = inputArray(mat, rows, cols, choice);
		


		printf("Исходный массив:\n");
		for (i = 0; i < rows; i++) {
			for (j = 0; j < cols; j++) {
				printf("%d\t", mat[i * cols + j]);
			}
			printf("\n");
		}

		findColumnMax(mat, rows, cols, max);

		printf("Вывести максимум столбцов?(1 - Да, 0 - Нет):\n");
		scanf_s("%d", &k); 
		if (k == 1) {
			printf("Максимум в столбцах: ");
			for (j = 0; j < cols; j++) {
				printf("%d ", max[j]);
			}
			printf("\n");
		}
		else {
			printf("\n");
		}

		res = buildTransformed(mat, rows, cols, max, mat2);
		res_c = cols;
		res_r = (res + res_c - 1) / res_c;

		printf("\nПреобразованный массив:\n");
		for (i = 0; i < res_r; i++) {
			for (j = 0; j < res_c; j++) {
				int index = i * res_c + j;
				if (index < res)
					printf("%d\t ", mat2[index]);
				else
					printf("\t ");
			}
			printf("\n");
		}

		free(mat);
		free(mat2);
		free(max);

		printf("Желаете начать заново? (1 - Да, 2 - Нет): ");
		scanf_s("%d", &c); 
	} while (c == 1);

	return 0;
}
