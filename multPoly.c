/*#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
	int coeff;
	int eX;
	int eY;
	int eZ;
} term;

typedef struct {
	term* data;
	int size;
} termarray;

int compareY(const void* a, const void* b) {
	const term* p1 = (const term*)a;
	const term* p2 = (const term*)b;
	if (p1->eY != p2->eY) return p2->eY - p1->eY;
	else if (p1->eX != p2->eX) return p2->eX - p1->eX;
	else return p2->eZ - p1->eZ;
}

termarray multPoly(term a[],int n1,term b[],int n2) {
	termarray result = {NULL,n1 * n2 };
	result.data = (term*)malloc(result.size*sizeof(term));
	if (result.data == NULL) {
		fprintf(stderr, "Memory allocation failure!\n");
		exit(1);
	}

	int k = 0;
	for (int i = 0; i < n1; i++) {
		for (int j = 0; j < n2; j++) {
			result.data[k].coeff = a[i].coeff * b[j].coeff;
			result.data[k].eX = a[i].eX + b[j].eX;
			result.data[k].eY = a[i].eY + b[j].eY;
			result.data[k].eZ = a[i].eZ + b[j].eZ;
			k++;
		}
	}
	qsort(result.data, result.size, sizeof(term), compareY);

	for (int i = 0; i < result.size-1; i++) {
		if (result.data[i].eX == result.data[i + 1].eX && result.data[i].eY == result.data[i + 1].eY && result.data[i].eZ == result.data[i + 1].eZ) {
			result.data[i].coeff += result.data[i + 1].coeff;
			for (int j = i + 1; j < result.size - 1; j++)
				result.data[j] = result.data[j + 1];
			result.size--;
			i--;
		}
	}
	return result;
}

void print_poly(term *rs,int s) {
	for (int i = 0; i < s; i++) {
		
		if (rs[i].coeff == 0) continue;

		if (i != 0 && rs[i].coeff>0) printf("+");
		if (rs[i].eX == 0 && rs[i].eY == 0 && rs[i].eZ == 0)
			printf("%d", rs[i].coeff);
		else {
			printf("%d", rs[i].coeff);
			if (rs[i].eY > 0) printf("y^%d", rs[i].eY);
			if (rs[i].eX > 0) printf("x^%d", rs[i].eX);
			if (rs[i].eZ > 0) printf("z^%d", rs[i].eZ);
		}
	}
	printf("\n\n");
}

int main() {
	term A1[] = { {3,0,7,0},{4,4,0,0},{-1,0,0,0} };
	term B1[] = { {5,4,0,0},{-3,0,2,0},{7,0,0,0} };
	term A2[] = { {4,0,7,0},{-4,4,0,0},{-1,0,0,0} };
	term B2[] = { {2,0,7,0},{-3,1,0,0},{1,0,0,0} };
	term A3[] = { {15,4,7,0},{-9,0,9,0},{21,0,7,0},{20,8,0,0} };
	term B3[] = { {-12,4,2,0},{23,4,0,0},{3,0,2,0},{-7,0,0,0} };
	term A4[] = { {15,4,7,3},{-9,0,9,2},{21,0,7,0},{20,8,0,0} };
	term B4[] = { {-12,4,2,2},{23,4,0,0},{3,0,2,0},{-7,0,0,0} };

	termarray rs1 = multPoly(A1, sizeof(A1) / sizeof(term), B1, sizeof(B1) / sizeof(term));
	printf("1)test case: ");
	print_poly(rs1.data, rs1.size);
	free(rs1.data);

	printf("2)general case: ");
	termarray rs2 = multPoly(A2, sizeof(A2) / sizeof(term), B2, sizeof(B2) / sizeof(term));
	print_poly(rs2.data, rs2.size);
	free(rs2.data);

	printf("3)extreme case: ");
	termarray rs3 = multPoly(A3, sizeof(A3) / sizeof(term), B3, sizeof(B3) / sizeof(term));
	print_poly(rs3.data, rs3.size);
	free(rs3.data);

	printf("4)extreme case2: ");
	termarray rs4= multPoly(A4, sizeof(A4) / sizeof(term), B4, sizeof(B4) / sizeof(term));
	print_poly(rs4.data, rs4.size);
	free(rs4.data);
	
	return 0;
}*/