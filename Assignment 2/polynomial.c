#include <stdio.h>
#include <stdlib.h>
#include "polynomial.h"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/

Poly *InitPoly(Poly *P) {
    P = (Poly *)malloc(sizeof(Poly));
    P->Degree = 0;
    P->Coef = NULL;
    return P;
}

Poly *CreatePoly(Poly *P) {
    P->Coef = (double *)calloc(P->Degree + 1, sizeof(double));
    return P;
}

Poly *PolyZero(Poly *P, int Degree) {
    P->Degree = Degree;
    P = CreatePoly(P);
    for (int i = 0; i <= Degree; i++) {
        P->Coef[i] = 0;
    }
    return P;
}

void PrintPoly(Poly *P) {
    for (int i = P->Degree; i >= 0; i--) {
        printf("%.2lf", P->Coef[i]);
        if (i > 0) {
            printf("x^%d ", i);
            if (P->Coef[i - 1] >= 0)
                printf("+ ");
        }
    }
    printf("\n");
}

double EvalPoly(Poly *P, double x) {
    double result = 0;
    for (int i = P->Degree; i >= 0; i--) {
        result = result * x + P->Coef[i];
    }
    return result;
}

double DeflatePoly(Poly *P, Poly *Q, double x) {
    Q->Degree = P->Degree - 1;
    Q = CreatePoly(Q);
    Q->Coef[Q->Degree] = P->Coef[P->Degree];
    
    for (int i = P->Degree - 1; i >= 0; i--) {
        Q->Coef[i] = P->Coef[i + 1] + Q->Coef[i + 1] * x;
    }
    
    return P->Coef[0] + Q->Coef[0] * x;
}

Poly *DerivativePoly(Poly *P, Poly *Q) {
    Q->Degree = P->Degree - 1;
    Q = CreatePoly(Q);
    
    for (int i = 1; i <= P->Degree; i++) {
        Q->Coef[i - 1] = P->Coef[i] * i;
    }
    
    return Q;
}

double EvalPolyNDeriv(Poly *P, int FnDeriv, double x) {
    Poly *Q = NULL;
    Q = InitPoly(Q);
    for (int i = 0; i < FnDeriv; i++) {
        P = DerivativePoly(P, Q);
    }
    return EvalPoly(P, x);
}

void DestroyPoly(Poly *P) {
    free(P->Coef);
    free(P);
}

void GenerateData(Poly *P) {
    for (int i = 0; i <= P->Degree; i++) {
        P->Coef[i] = (double)(rand() % 100);
    }
}

int CopyPoly(Poly *P, Poly *Q) {
    Q->Degree = P->Degree;
    Q = CreatePoly(Q);
    
    for (int i = 0; i <= P->Degree; i++) {
        Q->Coef[i] = P->Coef[i];
    }
    
    return 1;
}

Poly *ScaleMult(Poly *P, double k) {
    Poly *Q = NULL;
    Q = InitPoly(Q);
    Q->Degree = P->Degree;
    Q = CreatePoly(Q);
    
    for (int i = 0; i <= P->Degree; i++) {
        Q->Coef[i] = P->Coef[i] * k;
    }
    
    return Q;
}

Poly *AddPoly(Poly *P, Poly *Q) {
    Poly *R = NULL;
    R = InitPoly(R);
    int maxDegree = P->Degree > Q->Degree ? P->Degree : Q->Degree;
    R->Degree = maxDegree;
    R = CreatePoly(R);
    
    for (int i = 0; i <= maxDegree; i++) {
        if (i <= P->Degree) R->Coef[i] += P->Coef[i];
        if (i <= Q->Degree) R->Coef[i] += Q->Coef[i];
    }
    
    return R;
}

Poly *SubPoly(Poly *P, Poly *Q) {
    Poly *R = NULL;
    R = InitPoly(R);
    int maxDegree = P->Degree > Q->Degree ? P->Degree : Q->Degree;
    R->Degree = maxDegree;
    R = CreatePoly(R);
    
    for (int i = 0; i <= maxDegree; i++) {
        if (i <= P->Degree) R->Coef[i] += P->Coef[i];
        if (i <= Q->Degree) R->Coef[i] -= Q->Coef[i];
    }
    
    return R;
}

Poly *MulPoly(Poly *P, Poly *Q) {
    Poly *R = NULL;
    R = InitPoly(R);
    R->Degree = P->Degree + Q->Degree;
    R = CreatePoly(R);
    
    for (int i = 0; i <= P->Degree; i++) {
        for (int j = 0; j <= Q->Degree; j++) {
            R->Coef[i + j] += P->Coef[i] * Q->Coef[j];
        }
    }
    
    return R;
}

Poly *DivPoly(Poly *P, Poly *Q) {
    if (Q->Degree == 0 && Q->Coef[0] == 0) {
        printf("Division by zero polynomial is undefined!\n");
        return NULL;
    }
    
    Poly *R = NULL;
    R = InitPoly(R);
    R->Degree = P->Degree - Q->Degree;
    R = CreatePoly(R);
    
    for (int i = P->Degree; i >= Q->Degree; i--) {
        R->Coef[i - Q->Degree] = P->Coef[i] / Q->Coef[Q->Degree];
        for (int j = Q->Degree; j >= 0; j--) {
            P->Coef[i - Q->Degree + j] -= R->Coef[i - Q->Degree] * Q->Coef[j];
        }
    }
    
    return R;
}
