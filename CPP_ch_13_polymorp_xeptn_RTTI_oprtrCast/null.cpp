


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-





// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-







// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-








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



/* 2. What is type info?

2. type info is a class that encapsulates information about a data type. A reference to a
type info object is returned by the typeid operator.
*/




/* 3. What operator determines the type of an object?
3. typeid.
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





/* 
Example 1:
                Can a dynamic cast cast away const-ness?

            ans: No.

                Fill in the blank:
                A dynamic cast succeeds only if the object being cast is-
                    a pointer to either an object of the target type or 
                    an object ________ from the target type.

            ans: "derived."




// ----  rev[22-Dec-2026]  ----
