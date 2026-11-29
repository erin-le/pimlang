#include <stdbool.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

typedef struct PimLangInterpreter PimLangInterpreter;

typedef struct sequence_context sequence_context;
typedef enum {
    // FloatLiteral,
    // BoolLiteral,
    // NumberLiteral,
    FLOAT,
    BOOL,
    INT,
    Add,
    Subtract,
    Multiply,
    Divide,
    Less,
    Equal,
    // Floor,
    // Ceiling,
    // Modulo,
    // Abs
    FLOOR,
    CEILING,
    MODULO,
    ABS
} expr;

typedef enum {
    FLOAT_AND_FLOAT,
    FLOAT_AND_INT,
    INT_AND_FLOAT,
    INT_AND_INT,
    NOT_TWO_ARG
} two_arg_combos;

typedef float FloatLiteral;
typedef bool BoolLiteral;
typedef int NumberLiteral;
typedef union {
    FloatLiteral f;
    BoolLiteral b;
    NumberLiteral i;
} Literal;

typedef struct {
    char* name;
    Literal val;
} variable_store;

// either expand this out to 4 function signatures or modify the add, mul, etc. functions themselves
typedef Literal (*two_arg_expr_signature)(Literal, Literal); // add, subract, mul, div, less, equal, modulo

typedef Literal (*one_arg_expr_signature)(Literal); //floor, ceiling, abs

typedef void(*setvar_signature)(PimLangInterpreter* interpreter, char* v, Literal* x, expr sig_type, two_arg_combos combos); // void* prog, //variable_store* store



typedef enum {
    // TWO_ARG_EXPR,
    // ONE_ARG_EXPR,
    SEQUENCE,
    SETVAR,
    INPUT,
    OUTPUT,
    IF,
    WHILE,
    GETADDR,
    DEREFERENCE,
    NEARADD,
    NEARMUL,
    NEARDOT,
    NEARCHASE
} signature;

typedef void (*sequence_signature)(PimLangInterpreter *interpreter, void* prog1, void* prog2, void *prog1_args, void* prog2_args, signature prog1_signature, signature prog2_signature);
// enum PimLang {
//     Sequence,
//     SetVar,
//     Input,
//     Output,
//     If,
//     While,
//     GetAddr,
//     Dereference,
//     NearAdd,
//     NearMul,
//     NearDot,
//     NearChase
// };

// float FloatLiteral(float x) {
//     return x;
// }

// bool BoolLiteral(bool x) {
//     return x;
// }

// int NumberLiteral(int x) {
//     return x;
// }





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


// void Sequence(void* a, void* b) {}

// typedef struct{
//     char* name;
//     FloatLiteral val;
// } variable_float;

// typedef struct {
//     char* name;
//     FloatLiteral val;
// } variable_bool;

// typedef struct {
//     char* name;
//     FloatLiteral val;
// } variable_int;
// typedef union {
//     variable_float f;
//     variable_bool b;
//     variable_int i;
// } variable_store;



//
// for SetVar
// void SetVarFloat(variable_store* store, char* v, FloatLiteral x) {
//     variable_store tmp = {v, x};
//     *store = tmp;
// }
// void SetVarBool(variable_store* store, char* v, BoolLiteral x) {
//     variable_store tmp = {v, x};
//     *store = tmp;
// }
// void SetVarInt(variable_store* store, char* v, NumberLiteral x) {
//     variable_store tmp = {v, x};
//     *store = tmp;
// }
// #define SetVar(s, v, x) \
//     _Generic((x), \
//         FloatLiteral: SetVarFloat(s,v,x), \
//         BoolLiteral: SetVarBool(s,v,x), \
//         NumberLiteral: SetVarInt(s,v,x) \
// )
//

// typedef enum {
//     FLOAT,
//     BOOL,
//     INT,
//     // TWO_ARG_EXPR,
//     // ONE_ARG_EXPR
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
// } setvar_signatures;

void SetVarFloat(variable_store* store, char* v, Literal x) {
    variable_store tmp = {v, {x.f}};
    *store = tmp;
}

void SetVarBool(variable_store* store, char* v, Literal x) {
    variable_store tmp = {v, {x.b}};
    *store = tmp;
}

void SetVarInt(variable_store* store, char* v, Literal x) {
    variable_store tmp = {v, {x.i}};
    *store = tmp;
}

struct PimLangInterpreter{
    // int** pimlang_interpreter_memory;
    variable_store* interpreter_variable_store;
    int interpreter_variable_store_capacity;
    int interpreter_variable_store_index;

    // void* add;
    // void* set_var_float;
    // void* set_var_bool;
    // void* set_var_int;
    // void (*set_var_float)(variable_store*, char*, Literal);
    // void (*set_var_bool)(variable_store*, char*, Literal);
    // void (*set_var_int)(variable_store*, char*, Literal);
    // void (*set_var)(variable_store*, char*, Literal*, expr, two_arg_combos); //void*, 
    
};

typedef struct {
    PimLangInterpreter* interpreter;
    char* v;
    // void* prog;
    Literal* x;
    expr sig_type;
    two_arg_combos combos;
} setvar_context;


void SetVar(PimLangInterpreter* interpreter, char* v, Literal* x, expr sig_type, two_arg_combos combos ) { // void* prog, 
    variable_store tmp_store;
    switch (sig_type){
        case FLOAT:
            // SetVarFloat(interpreter->interpreter_variable_store, v, *x);
            tmp_store = (variable_store){v, {.f = x[0].f}};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store; //move this line of code to the bottom of the switch after everything implemented.
            break;
        
        case BOOL:
            // SetVarBool(interpreter->interpreter_variable_store, v, *x);
            tmp_store = (variable_store){v, {.b = x[0].b}};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
            break;
        
        case INT:
            // SetVarInt(interpreter->interpreter_variable_store, v, *x);
            tmp_store = (variable_store){v, {.i = x[0].i}};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
            break;
        
        Literal tmp;
        case Add:
            switch (combos)
            {
                case FLOAT_AND_FLOAT:
                    tmp.f = Add(x[0].f, x[1].f);
                    break;
                case FLOAT_AND_INT:
                    tmp.f = Add(x[0].f, x[1].i);
                    break;
                case INT_AND_FLOAT:
                    tmp.f = Add(x[0].i, x[1].f);
                    break;
                case INT_AND_INT:
                    tmp.i = Add(x[0].i, x[1].i);
                    break;
                case NOT_TWO_ARG:
                    printf("Add must take two args!\n");
                    exit(1);
            }
            
            tmp_store = (variable_store ) {v, tmp};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
            break;
        case Subtract: 
            switch (combos)
            {
                case FLOAT_AND_FLOAT:
                    tmp.f =  Subtract(x[0].f, x[1].f);
                    break;
                case FLOAT_AND_INT:
                    tmp.f = Subtract(x[0].f, x[1].i);
                    break;
                case INT_AND_FLOAT:
                    tmp.f = Subtract(x[0].i, x[1].f);
                    break;
                case INT_AND_INT:
                    tmp.i = Subtract(x[0].i, x[1].i);
                    break;
                case NOT_TWO_ARG:
                    printf("Subtract must take two args!\n");
                    exit(1);
            }
            tmp_store = (variable_store ) {v, tmp};
            break;
        
        case Multiply: {
            switch (combos)
            {
                case FLOAT_AND_FLOAT:
                    tmp.f =  Multiply(x[0].f, x[1].f);
                    break;
                case FLOAT_AND_INT:
                    tmp.f = Multiply(x[0].f, x[1].i);
                    break;
                case INT_AND_FLOAT:
                    tmp.f = Multiply(x[0].i, x[1].f);
                    break;
                case INT_AND_INT:
                    tmp.i = Multiply(x[0].i, x[1].i);
                    break;
                case NOT_TWO_ARG:
                    printf("Multiply must take two args!\n");
                    exit(1);
            }
            tmp_store = (variable_store ) {v, tmp};
            break;
        }
        case Divide: {
            switch (combos)
            {
                case FLOAT_AND_FLOAT:
                    tmp.f = Divide(x[0].f, x[1].f);
                    break;
                case FLOAT_AND_INT:
                    tmp.f = Divide(x[0].f, x[1].i);
                    break;
                case INT_AND_FLOAT:
                    tmp.f = Divide(x[0].i, x[1].f);
                    break;
                case INT_AND_INT:
                    tmp.i = Divide(x[0].i, x[1].i);
                    break;
                case NOT_TWO_ARG:
                    printf("Divide must take two args!\n");
                    exit(1);
            }
            tmp_store = (variable_store ) {v, tmp};
            break;
        }
        case Less: {
            break;
        }
        case Equal: {
            break;
        }
        case FLOOR: {
            break;
        }
        case CEILING: {
            break;
        }
        case MODULO: {
            break;
        }
        case ABS: {
            break;
        }
        // case TWO_ARG_EXPR:{
        //     two_arg_expr_signature typed_prog = (two_arg_expr_signature) prog;
        //     variable_store tmp = {v, typed_prog(x[0], x[1])};
        //     *store = tmp;
        // }
        // case ONE_ARG_EXPR:{
        //     one_arg_expr_signature typed_prog = (one_arg_expr_signature) prog;
        //     variable_store tmp = {v, typed_prog(x[0])};
        //     *store = tmp;
        // }

    }
    // interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
}



PimLangInterpreter init_pimlang_interpreter() { //int mem_rows, int mem_cols
    PimLangInterpreter interpreter = {
        .interpreter_variable_store_capacity = 5,
        .interpreter_variable_store_index = 0,
        .interpreter_variable_store = malloc(5 * sizeof(variable_store)),
        // .add = Add;
        // .set_var_float = SetVarFloat,
        // .set_var_bool = SetVarBool,
        // .set_var_int = SetVarInt
        // .set_var = SetVar


    };
    return interpreter;
}

void free_pimlang_interpreter(PimLangInterpreter *interpreter) {
    free(interpreter -> interpreter_variable_store);
}

void manage_variable_store(PimLangInterpreter *interpreter) {
    interpreter -> interpreter_variable_store_index++;
    if (interpreter->interpreter_variable_store_index == interpreter->interpreter_variable_store_capacity) {
        interpreter->interpreter_variable_store_capacity += 5;
        interpreter->interpreter_variable_store = realloc(interpreter->interpreter_variable_store, interpreter-> interpreter_variable_store_capacity * sizeof(variable_store));
    }
}
// .pimlang_interpreter_memory = malloc(mem_rows * mem_cols * sizeof(variable_store)) 

void interpret(PimLangInterpreter *interpreter, void* pimlang_prog){}


struct sequence_context{
    PimLangInterpreter *interpreter;
    void *prog1;
    void *prog2;
    void *prog1_args;
    void *prog2_args;
    signature prog1_signature;
    signature prog2_signature;

};


void execute(PimLangInterpreter *interpreter, void* prog, void* prog_args, signature prog_signature){
    switch (prog_signature) {
        // case TWO_ARG_EXPR:{
        //     two_arg_expr_signature typed_prog = (two_arg_expr_signature) prog;
        //     Literal* typed_prog_args = (Literal*) prog_args;
        //     typed_prog(typed_prog_args[0], typed_prog_args[1]);
        //     break;
        // }
        // case ONE_ARG_EXPR:{
        //     one_arg_expr_signature typed_prog = (one_arg_expr_signature) prog;
        //     Literal* typed_prog_args = (Literal*) prog_args;
        //     typed_prog(typed_prog_args[0]);
        //     break;
        // }
        case SEQUENCE:{
            sequence_signature typed_prog = (sequence_signature) prog;
            sequence_context sequence_args = *(sequence_context*) prog_args;
            typed_prog(sequence_args.interpreter, sequence_args.prog1, sequence_args.prog2, sequence_args.prog1_args, sequence_args.prog2_args, sequence_args.prog1_signature, sequence_args.prog2_signature);
            break;
        }
        case SETVAR:{
            setvar_signature typed_prog = (setvar_signature) prog;
            setvar_context setvar_args = *(setvar_context*) prog_args;
            typed_prog(setvar_args.interpreter, setvar_args.v, setvar_args.x, setvar_args.sig_type, setvar_args.combos); //setvar_args.prog,
            manage_variable_store(interpreter);
            break;
        }
        case INPUT:{
            break;
        }
        case OUTPUT:{
            break;
        }
        case IF:{
            break;
        }
        case WHILE:{
            break;
        }
        case GETADDR:{
            break;
        }
        case DEREFERENCE:{
            break;
        }
        case NEARADD:{
            break;
        }
        case NEARMUL:{
            break;
        }
        case NEARDOT:{
            break;
        }
        case NEARCHASE:{
            break;
        }

    }

}



void Sequence(PimLangInterpreter *interpreter, void* prog1, void* prog2, void *prog1_args, void* prog2_args, signature prog1_signature, signature prog2_signature){
    execute(interpreter, prog1, prog1_args, prog1_signature);
    execute(interpreter, prog2, prog2_args, prog2_signature);

}

int main(void) {
    // NumberLiteral a = 3;
    // FloatLiteral b = 4.5;

    Literal a = {.i = 3};
    Literal b = {.f = 4.5};
    Literal c[] = {a,b};

    // printf("%f\n", c);

    // FloatLiteral d = Ceiling(c);
    // printf("%f\n", d);


    PimLangInterpreter interpreter = init_pimlang_interpreter();
    setvar_context ctx1 = { &interpreter, "a", &a, INT, NOT_TWO_ARG };
    setvar_context ctx2 = { &interpreter, "b", &b, FLOAT, NOT_TWO_ARG };
    sequence_context ctx3 = {&interpreter, SetVar, SetVar, &ctx1, &ctx2, SETVAR, SETVAR };
    setvar_context ctx4 = { &interpreter, "c", c, Add, INT_AND_FLOAT};
    // Sequence(&interpreter, SetVar, SetVar, &ctx1, &ctx2, SETVAR, SETVAR);

    Sequence(&interpreter, Sequence, SetVar, &ctx3, &ctx4, SEQUENCE, SETVAR);
    // printf(""interpreter.interpreter_variable_store[0]);
    free_pimlang_interpreter(&interpreter);
}