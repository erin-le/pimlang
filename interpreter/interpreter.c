#include <stdbool.h> 
#include <math.h>
#include <stdio.h>

// enum expr {
//     FloatLiteral,
//     BoolLiteral,
//     NumberLiteral,
//     Add,
//     Subtract,
//     Multiply,
//     Divide,
//     Less,
//     Equal,
//     Floor,
//     Ceiling,
//     Modulo,
//     Abs
// };

enum PimLang {
    Sequence,
    SetVar,
    Input,
    Output,
    If,
    While,
    GetAddr,
    Dereference,
    NearAdd,
    NearMul,
    NearDot,
    NearChase
};

// float FloatLiteral(float x) {
//     return x;
// }

// bool BoolLiteral(bool x) {
//     return x;
// }

// int NumberLiteral(int x) {
//     return x;
// }

typedef float FloatLiteral;
typedef bool BoolLiteral;
typedef int NumberLiteral;



// #define Add(a,b) \
//     _Generic((a), \
//         float: _Generic((b), float: a + b, int: a + (float) b), \
//         int: _Generic((b), float: (float) a + b, int: a + b) \
//     )(a,b)




// for adding. If any argument is a float, cast the int (if any) to a float,
// and return a float. Otherwise, if both args are ints, return an int

// important note: _Generic only works with C11 onward

 #define Add(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a + b, \
            NumberLiteral: a + (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a + b, \
            NumberLiteral: a + b) \
    )//(a,b)

#define Subtract(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a - b, \
            NumberLiteral: a - (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a - b, \
            NumberLiteral: a - b) \
    )//(a,b)


#define Multiply(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a * b, \
            NumberLiteral: a * (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a * b, \
            NumberLiteral: a * b) \
    )//(a,b)


#define Divide(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a / b, \
            NumberLiteral: a / (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a / b, \
            NumberLiteral: a / b) \
    )//(a,b)


// float add_float_float(float a, float b) {
//     return a+b;
// }

// float add_int_float(int a, float b) {
//     return (float) a + b;
// }

// float add_float_int(float a, int b) {
//     return a + (float) b;
// }

// int add_int_int(int a, int b) {
//     return a + b;
// }

#define Less(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a < b, \
            NumberLiteral: a < (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a < b, \
            NumberLiteral: a < b) \
    )//(a,b)

#define Equal(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a == b, \
            NumberLiteral: a == (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a == b, \
            NumberLiteral: a == b) \
    )//(a,b)


// in C, both floor and ceil take and return doubles
FloatLiteral Floor(FloatLiteral a) {
    return floor(a);
}

FloatLiteral Ceiling(FloatLiteral a) {
    return ceil(a);
}


NumberLiteral Modulo(NumberLiteral a, NumberLiteral b) {
    return a % b;
}

// maybe this should only be defined for NumberLiteral?

#define Abs(a) \
    _Generic((a), \
        FloatLiteral: fabs(a),\
        NumberLiteral: abs(a) \
    )//(a,b)


int main(void) {

    NumberLiteral a = 3;
    FloatLiteral b = 4.5;

    FloatLiteral c =  Add(a, b);

    printf("%f\n", c);

    FloatLiteral d = Ceiling(c);
    printf("%f\n", d);
}