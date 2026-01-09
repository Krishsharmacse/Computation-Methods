#include <stdio.h>
#include "polynomial.c"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
int main() {
    Poly *P = InitPoly(P);
    P->Degree = 2;
    CreatePoly(P);
    P->Coef[2] = 3;
    P->Coef[1] = 2;
    P->Coef[0] = 1;

    __mingw_printf("Polynomial P(x): ");
    PrintPoly(P);

    double value = EvalPoly(P, 2);
    __mingw_printf("P(2) = %.2f\n", value);

    Poly *Q = InitPoly(Q);
    Q->Degree = 1;
    CreatePoly(Q);
    Q->Coef[1] = 1;
    Q->Coef[0] = 1;

    __mingw_printf("Polynomial Q(x): ");
    PrintPoly(Q);

    Poly *R = AddPoly(P, Q);
    __mingw_printf("P(x) + Q(x): ");
    PrintPoly(R);

    Poly *S = MulPoly(P, Q);
    __mingw_printf("P(x) * Q(x): ");
    PrintPoly(S);

    Poly *T = DivPoly(P, Q);
    __mingw_printf("P(x) / Q(x): ");
    if (T != NULL) {
        PrintPoly(T);
    }

    DestroyPoly(P);
    DestroyPoly(Q);
    DestroyPoly(R);
    DestroyPoly(S);
    DestroyPoly(T);

    return 0;
}
