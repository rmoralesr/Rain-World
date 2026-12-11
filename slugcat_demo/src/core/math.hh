#ifndef MATH_HH
#define MATH_HH 1

#include "types.hh"

int Max(int n1, int n2);
float Max(float n1, float n2);
int Min(int n1, int n2);
float Min(float n1, float n2);

int Abs(int n);
float Abs(float n);

int Digits(int value);

int Pow(int base, int exp);
float Pow(float base, int exp);

float Sqrt(float n, int steps = 50);

bool IsZero(Vector2_t v);
bool IsZero(Vector2f_t v);

void Print(Vector2_t v);
void Print(Vector2f_t v);

Vector2_t Sum(Vector2_t v1, Vector2_t v2);
Vector2f_t Sum(Vector2f_t v1, Vector2f_t v2);

Vector2_t Sub(Vector2_t v1, Vector2_t v2);
Vector2f_t Sub(Vector2f_t v1, Vector2f_t v2);

Vector2_t Mult(Vector2_t v, int n);
Vector2f_t Mult(Vector2f_t v, float n);

Vector2_t Div(Vector2_t v, int n);
Vector2f_t Div(Vector2f_t v, float n);

Vector2_t Abs(Vector2_t v);
Vector2f_t Abs(Vector2f_t v);

Vector2_t ToInt(Vector2f_t v);
Vector2f_t ToFloat(Vector2_t v);

float Length(Vector2f_t v);
float Length(Vector2_t v);

Vector2f_t Normalized(Vector2f_t v);
Vector2f_t Normalized(Vector2_t v);

Vector2f_t Perpendicular(Vector2f_t v);

bool Equal(Vector2_t v1, Vector2_t v2);
bool Equal(Vector2f_t v1, Vector2f_t v2);


bool IsZero(Rect_t r);
Rect_t Moved(Rect_t r, Vector2_t v);
Rect_t Extended(Rect_t r, Vector2_t v);
Vector2_t Center(Rect_t r);
void SetCenter(Rect_t *r, Vector2_t center);

Color_t ColorFromArray(unsigned char RGBA[4]);
bool Equal(Color_t c1, Color_t c2);


#endif // MATH_HH