#ifndef POLYNOMIAL_H_INCLUDED
#define POLYNOMIAL_H_INCLUDED
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
typedef struct {
    int Degree;
    double *Coef;
} Poly; 


Poly *InitPoly(Poly *P);
Poly *CreatePoly(Poly *P);
Poly *PolyZero(Poly *P, int Degree);
void PrintPoly(Poly *P);
double EvalPoly(Poly *P, double x);
double DeflatePoly(Poly *P, Poly *Q, double x);
Poly *DerivativePoly(Poly *P, Poly *Q);
double EvalPolyNDeriv(Poly *P, int FnDeriv, double x);
void DestroyPoly(Poly *P);
void GenerateData(Poly *P);

int CopyPoly(Poly *P, Poly *Q);
Poly *ScaleMult(Poly *P, double k);
Poly *AddPoly(Poly *P, Poly *Q);
Poly *SubPoly(Poly *P, Poly *Q);
Poly *MulPoly(Poly *P, Poly *Q);
Poly *DivPoly(Poly *P, Poly *Q);

#endif 
