


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-


// ----  rev[24-Dec-2026]  ----

// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-

Before proceeding, you should be able to correctly answer the following questions and do the
exercises.


/* 1. What are the casting operators and what do they do?

1. In addition to the C-like cast, the casting operators are
Operator Purpose
dynamic cast Performs a polymorphic cast
reinterpret cast Converts one type of pointer into another
static cast Performs a "normal" cast
const cast Casts away const-ness
*/



/* Example 2:   What is type_info?
                What operator determines the type of an object?

            ans:
                "typeid" operator determines the type of the object
                Where type_info is a "class" that "encapsulates information" about a data type.
                A reference to a "type_info object" is returned by the "typeid" operator.
*/




/* 4. Given this fragment, show how to determine whether p points to an object of Base or an
object of Derived.

class Base {
    virtual void f() {}
};

class Derived : public Base {
};

int main() {
    Base *p, b_ob;
    Derived d_ob;
    // ...



4. if( typeid ( Derived ) == typeid (*p))
cout << "p points to derived object \n";
else
cout << "p points to a Base object \n";
 */












