#include <stdio.h>
#include <stdlib.h>

typedef struct {
int coeff;
int eX, eY, eZ;
} term;

typedef struct {
term* data;
int size;
} Poly;

int compareY(const void* a, const void* b) {
const term* p1 = (const term*)a;
const term* p2 = (const term*)b;
if (p1->eY != p2->eY) return p2->eY - p1->eY;
else if (p1->eX != p2->eX) return p2->eX - p1->eX;
else return p2->eZ - p1->eZ;
}

Poly multPoly(term p1[], int n1, term p2[], int n2) {
    Poly result = { NULL, n1 * n2 };
    result.data = (term*)malloc(result.size * sizeof(term));

    if (result.data == NULL) {
    fprintf(stderr, "Memory allocation failure!\n");
    exit(1);
    }
    
    int k=0;
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            result.data[k].coeff = p1[i].coeff * p2[j].coeff;
            result.data[k].eX = p1[i].eX + p2[j].eX;
            result.data[k].eY = p1[i].eY + p2[j].eY;
            result.data[k].eZ = p1[i].eZ + p2[j].eZ;
            k++;    
        }
    }

    qsort(result.data, result.size, sizeof(term), compareY);
    
    int target = 0;
    for(int next=1; next<result.size; next++) {
        if(result.data[target].eX == result.data[next].eX && result.data[target].eY == result.data[next].eY && result.data[target].eZ == result.data[next].eZ) {
            result.data[target].coeff += result.data[next].coeff;
        } else {
            target++;
            result.data[target] = result.data[next];
        }
    }
    result.size = target + 1;
    return result;
}

void print_poly(Poly *rs) {
    for (int i = 0; i < rs->size; i++) {
        if(rs->data[i].coeff == 0) continue;

        if(rs->data[i].coeff > 0 && i > 0) printf("+");
        if (rs->data[i].eX == 0 && rs->data[i].eY == 0 && rs->data[i].eZ == 0)
			printf("%d", rs->data[i].coeff);
		else {
			printf("%d", rs->data[i].coeff);
			if (rs->data[i].eX > 0) printf("x^%d*", rs->data[i].eX);
            if (rs->data[i].eY > 0) printf("y^%d*", rs->data[i].eY);
			if (rs->data[i].eZ > 0) printf("z^%d", rs->data[i].eZ);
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

	Poly rs1 = multPoly(A1, sizeof(A1) / sizeof(term), B1, sizeof(B1) / sizeof(term));
	printf("1)test case: ");
	print_poly(&rs1);
	free(rs1.data);

	printf("2)general case: ");
	Poly rs2 = multPoly(A2, sizeof(A2) / sizeof(term), B2, sizeof(B2) / sizeof(term));
	print_poly(&rs2);
	free(rs2.data);

	printf("3)extreme case: ");
	Poly rs3 = multPoly(A3, sizeof(A3) / sizeof(term), B3, sizeof(B3) / sizeof(term));
	print_poly(&rs3);
	free(rs3.data);

	printf("4)extreme case2: ");
	Poly rs4= multPoly(A4, sizeof(A4) / sizeof(term), B4, sizeof(B4) / sizeof(term));
	print_poly(&rs4);
	free(rs4.data);
	
	return 0;
}
