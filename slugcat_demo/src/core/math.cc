#include "math.hh"

int Max(int n1, int n2){
    if (n1 > n2) return n1;
    else return n2;
}
float Max(float n1, float n2){
    if (n1 > n2) return n1;
    else return n2;
}
int Min(int n1, int n2){
    if (n1 < n2) return n1;
    else return n2;
}
float Min(float n1, float n2){
    if (n1 < n2) return n1;
    else return n2;
}

int Abs(int n){
    if (n >= 0) return n;
    else return -n;
}
float Abs(float n){
    if (n >= 0) return n;
    else return -n;
}

int Digits(int value){
    int digits = 1;
    while (value / Pow(10, digits - 1) > 9) digits++;
    return digits; 
}

int Pow(int base, int exp){
    int resul = 1;
    for (int i = 0; i<exp; i++) resul *= base;
    return resul;
}
float Pow(float base, int exp){
    float resul = 1;
    for (int i = 0; i<exp; i++) resul *= base;
    return resul;
}

float Sqrt(float n, int steps){
    float resul = 0.5*n;
    while( Abs(n - resul*resul) > 0.01 && steps > 0) {
        resul = 0.5*(resul + n/resul);
        steps--;
    }
    return resul;
}

bool IsZero(Vector2_t v){
    return v.x == 0 && v.y == 0;
}
bool IsZero(Vector2f_t v){
    return v.x == 0 && v.y == 0;
}

void Print(Vector2_t v){
    printf("%d,%d\n", v.x,v.y);
}
void Print(Vector2f_t v){
    printf("%0.4f,%0.4f\n", v.x,v.y);
}

Vector2_t Sum(Vector2_t v1, Vector2_t v2){
    return {v1.x + v2.x, v1.y + v2.y};
}
Vector2f_t Sum(Vector2f_t v1, Vector2f_t v2){
    return {v1.x + v2.x, v1.y + v2.y};
}

Vector2_t Sub(Vector2_t v1, Vector2_t v2){
    return {v1.x - v2.x, v1.y - v2.y};
}
Vector2f_t Sub(Vector2f_t v1, Vector2f_t v2){
    return {v1.x - v2.x, v1.y - v2.y};
}

Vector2_t Mult(Vector2_t v, int n){
    return {v.x * n, v.y * n};
}
Vector2f_t Mult(Vector2f_t v, float n){
    return {v.x * n, v.y * n};
}

Vector2_t Div(Vector2_t v, int n){
    return {v.x / n, v.y / n};
}
Vector2f_t Div(Vector2f_t v, float n){
    return {v.x / n, v.y / n};
}

Vector2_t Abs(Vector2_t v){
    return {Abs(v.x), Abs(v.y)};
}
Vector2f_t Abs(Vector2f_t v){
    return {Abs(v.x), Abs(v.y)};
}

Vector2_t ToInt(Vector2f_t v){
    return {(int)v.x, (int)v.y};
}
Vector2f_t ToFloat(Vector2_t v){
    return {(float)v.x, (float)v.y};
}

float Length(Vector2f_t v){
    return Sqrt(Pow(v.x,2) + Pow(v.y,2));
}
float Length(Vector2_t v){
    return Length(ToFloat(v));
}

Vector2f_t Normalized(Vector2f_t v){
    if (IsZero(v)) return {0,0};
    else return Div(v, Length(v));
}
Vector2f_t Normalized(Vector2_t v){
    return Normalized(ToFloat(v));
}

Vector2f_t Perpendicular(Vector2f_t v){
    return {v.y, -v.x};
}

bool Equal(Vector2_t v1, Vector2_t v2){
    return v1.x == v2.x && v1.y == v2.y;
}
bool Equal(Vector2f_t v1, Vector2f_t v2){
    return v1.x == v2.x && v1.y == v2.y;
}


bool IsZero(Rect_t r){
    return r.size.x == 0 && r.size.y == 0;
}
Rect_t Moved(Rect_t r, Vector2_t v){
    return { Sum(r.position, v),  r.size};
}
Rect_t Extended(Rect_t r, Vector2_t v){
    return {Sub(r.position, Div(v, 2)), Sum(r.size, v)};
}
Vector2_t Center(Rect_t r){
    return Sum(r.position, Div(r.size,2));
}
void SetCenter(Rect_t *r, Vector2_t center){
    r->position = Sub(center, Div(r->size,2));
}


Color_t ColorFromArray(unsigned char RGBA[4]){
    return {RGBA[0],RGBA[1],RGBA[2],RGBA[3]};
}
bool Equal(Color_t c1, Color_t c2){
    return c1.r==c2.r && c1.g==c2.g && c1.b==c2.b && c1.a==c2.a;
}