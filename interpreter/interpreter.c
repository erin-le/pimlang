#include <stdbool.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

typedef struct PimLangInterpreter PimLangInterpreter;

typedef struct sequence_context sequence_context;
typedef enum {
    FLOAT,
    BOOL,
    INT,
    Add,
    Subtract,
    Multiply,
    Divide,
    Less,
    Equal,
    FLOOR,
    CEILING,
    MODULO,
    ABS
} expr;


// might want to rename this and expand it to also have one argument types, for 
// Abs. See comments below
typedef enum {
    FLOAT_AND_FLOAT,
    FLOAT_AND_INT,
    INT_AND_FLOAT,
    INT_AND_INT,
    NOT_TWO_ARG
    // INT_ONE_ARG,
    // FLOAT_ONE_ARG
} two_arg_combos; //expr_arg_types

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


// type definitions for function signature of SetVar and Sequence. 
// Called setvar_signature and sequence_signature. Used to cast void* function
// pointers to the correct type before using the function pointers to call the
// function.
typedef void(*setvar_signature)(PimLangInterpreter* interpreter, char* v, Literal* x, expr sig_type, two_arg_combos combos);

typedef void (*sequence_signature)(PimLangInterpreter *interpreter, void* prog1, void* prog2, void *prog1_args, void* prog2_args, pimlang_func prog1_func, pimlang_func prog2_func);
typedef enum {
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
} pimlang_func;


// Using _Generic allows us to take combinations of FloatLiteral and NumberLiteral
// types. Though with how SetVar is implemented further down, these might end up
// being redundant/ we might be able to get rid of these and just use normal C 
// addition, subtraction, other operations.

// important note: _Generic only works with C11 onward

#define Add(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a + b, \
            NumberLiteral: a + (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a + b, \
            NumberLiteral: a + b) \
    )

#define Subtract(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a - b, \
            NumberLiteral: a - (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a - b, \
            NumberLiteral: a - b) \
    )


#define Multiply(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a * b, \
            NumberLiteral: a * (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a * b, \
            NumberLiteral: a * b) \
    )


#define Divide(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b), \
            FloatLiteral: a / b, \
            NumberLiteral: a / (FloatLiteral) b), \
        NumberLiteral: _Generic((b), \
            FloatLiteral: (FloatLiteral) a / b, \
            NumberLiteral: a / b) \
    )

#define Less(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a < b, \
            NumberLiteral: a < (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a < b, \
            NumberLiteral: a < b) \
    )

#define Equal(a,b) \
    _Generic((a), \
        FloatLiteral: _Generic((b),\
            FloatLiteral: a == b, \
            NumberLiteral: a == (FloatLiteral) b), \
        NumberLiteral: _Generic((b),\
            FloatLiteral: (FloatLiteral) a == b, \
            NumberLiteral: a == b) \
    )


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
    )

struct PimLangInterpreter{
    variable_store* interpreter_variable_store;
    int interpreter_variable_store_capacity;
    int interpreter_variable_store_index;
};

typedef struct {
    PimLangInterpreter* interpreter;
    char* v;
    Literal* x;
    expr sig_type;
    two_arg_combos combos;
} setvar_context;


void SetVar(PimLangInterpreter* interpreter, char* v, Literal* x, expr sig_type, two_arg_combos combos ) {
    variable_store tmp_store;
    switch (sig_type){
        case FLOAT:
            tmp_store = (variable_store){v, {.f = x[0].f}};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store; // TODO: move this line of code to the bottom of the switch after everything implemented.
            break;
        
        case BOOL:
            tmp_store = (variable_store){v, {.b = x[0].b}};
            interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
            break;
        
        case INT:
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

    }
    // TODO: uncomment this after all cases have been implemented and remove this line
    // from each case
    // interpreter->interpreter_variable_store[interpreter->interpreter_variable_store_index] = tmp_store;
}

PimLangInterpreter init_pimlang_interpreter() {
    PimLangInterpreter interpreter = {
        .interpreter_variable_store_capacity = 5,
        .interpreter_variable_store_index = 0,
        .interpreter_variable_store = malloc(5 * sizeof(variable_store))
    };
    return interpreter;
}

void free_pimlang_interpreter(PimLangInterpreter *interpreter) {
    free(interpreter -> interpreter_variable_store);
}

void manage_variable_store(PimLangInterpreter *interpreter) {
    interpreter -> interpreter_variable_store_index++;
    // increase size of the variable store if necessary
    if (interpreter->interpreter_variable_store_index == interpreter->interpreter_variable_store_capacity) {
        interpreter->interpreter_variable_store_capacity += 5;
        interpreter->interpreter_variable_store = realloc(interpreter->interpreter_variable_store, interpreter-> interpreter_variable_store_capacity * sizeof(variable_store));
    }
}

// This should probably wrap execute
void interpret(PimLangInterpreter *interpreter, void* pimlang_prog){}


// For each case, cast the void* function pointer to the correct function type,
// extract the arguments to the function by casting prog_args to the correct
// ..._context type, 
void execute(PimLangInterpreter *interpreter, void* prog, void* prog_args, pimlang_func prog_signature){
    switch (prog_signature) {
        case SEQUENCE:{
            sequence_signature typed_prog = (sequence_signature) prog;
            sequence_context sequence_args = *(sequence_context*) prog_args;
            typed_prog(sequence_args.interpreter, sequence_args.prog1, sequence_args.prog2, sequence_args.prog1_args, sequence_args.prog2_args, sequence_args.prog1_func, sequence_args.prog2_func);
            break;
        }
        case SETVAR:{
            setvar_signature typed_prog = (setvar_signature) prog;
            setvar_context setvar_args = *(setvar_context*) prog_args;
            typed_prog(setvar_args.interpreter, setvar_args.v, setvar_args.x, setvar_args.sig_type, setvar_args.combos);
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

struct sequence_context{
    PimLangInterpreter *interpreter;
    void *prog1;
    void *prog2;
    void *prog1_args;
    void *prog2_args;
    pimlang_func prog1_func;
    pimlang_func prog2_func;

};

void Sequence(PimLangInterpreter *interpreter, void* prog1, void* prog2, void *prog1_args, void* prog2_args, pimlang_func prog1_func, pimlang_func prog2_func){
    execute(interpreter, prog1, prog1_args, prog1_func);
    execute(interpreter, prog2, prog2_args, prog2_func);
}

int main(void) {
    // This is a quick and dirty test to check if Add, Sequence, and SetVar
    // work. The uncommented Sequence corresponds to the following C code:
    // int a = 3;
    // float b = 4.5;
    // float c = 3 + 4.5;

    // The commented Sequence below corresponds to the following C code:
    // Sequence(&interpreter, SetVar, SetVar, &ctx1, &ctx2, SETVAR, SETVAR);

    // int a = 3;
    // float b = 4.5;

    Literal a = {.i = 3};
    Literal b = {.f = 4.5};
    Literal c[] = {a,b};

    PimLangInterpreter interpreter = init_pimlang_interpreter();
    // TODO: maybe it would be better for setvar_context to take actual values
    // instead of pointers to values or an array of values

    // TODO: maybe it would be better for SetVar and Sequence, etc. to only take
    //one arg, which would be a void* to the respective ..._context, then cast
    // and dereference the context in the body of the function. This would
    // mean that we could get rid of the setvar_signature, sequence_signature, etc.
    // typedefs, and only have one generic function signature typedef
    setvar_context ctx1 = { &interpreter, "a", &a, INT, NOT_TWO_ARG };
    setvar_context ctx2 = { &interpreter, "b", &b, FLOAT, NOT_TWO_ARG };
    sequence_context ctx3 = {&interpreter, SetVar, SetVar, &ctx1, &ctx2, SETVAR, SETVAR };
    setvar_context ctx4 = { &interpreter, "c", c, Add, INT_AND_FLOAT};

    Sequence(&interpreter, Sequence, SetVar, &ctx3, &ctx4, SEQUENCE, SETVAR);

    free_pimlang_interpreter(&interpreter);
}