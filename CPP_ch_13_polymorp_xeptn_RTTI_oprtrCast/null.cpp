


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-





// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


/* Example 1: What does the "typeid" operator do? Describe.
                Which header file is required in order to use "typeid"?

            ans:
                typeid returns information about the data type of a variable or object.
                It returns a reference to an object of the class "type_info" that contains type information.

                We must include <typeinfo> header that contains type information.
*/




/* Example 2: Along with the standard cast, C++ also has four casting operators. 
                Describe them and their usage?

            ans:
                Following are the four casting operators

                dynamic_cast:
                    Safely converts pointers or references between related polymorphic class types 
                    dynamic cast Performs a polymorphic cast
                    (usually used in inheritance).

                reinterpret_cast:
                    Converts a pointer or reference to a different type without changing the underlying data.

                static_cast:
                    Performs normal type conversions, such as converting an int to a float or between related class types.

                const_cast:
                    Adds or removes const or volatile qualifiers from a variable or pointer.
                    (i.e. removes const-ness)


            Note: 
                dynamic_cast requires a polymorphic class (a class with at least one virtual function) 
                when used for runtime-checked downcasting.
*/




/* Example 4: Complete the program to identify the type of object selected by the user. 


                #include <iostream>
                #include <typeinfo>

                class A {
                    virtual void f() {}
                };

                class B : public A {
                };


                int main() {
                    A *p, a_ob;
                    B b_ob;
                    C c_ob;
                    int i;

                    std::cout << " Enter 0 for A objects , ";
                    std::cout << "1 for B objects or ";
                    std::cout << "2 for C objects .\n";

                    std::cin >> i;

                    if(i==1) p = &b_Ob;
                    else if(i==2) p = & c_ob;
                    else p = & a_ob;

                    // report type of object selected by user

                    return 0;
                }
*/

#include <iostream>
#include <typeinfo>

class A {
    virtual void f() {}
};

class B : public A {
};

// creating C class
class C : public B {
};


int main() {
    A *p, a_ob;
    B b_ob;
    C c_ob;
    int i;

    std::cout << " Enter 0 for A objects , ";
    std::cout << "1 for B objects or ";
    std::cout << "2 for C objects .\n";

    std::cin >> i;

    if(i==1) 
        p = &b_ob;
    else if(i==2) 
        p = &c_ob;
    else 
        p = &a_ob;

    // report type of object selected by user
    if( typeid(*p) == typeid(A) ) std::cout << "A object ";
    if( typeid(*p) == typeid(B) ) std::cout << "B object ";
    if( typeid(*p) == typeid(C) ) std::cout << "C object ";

    return 0;
}





// typeid
/* Example 5: 
                Explain how can dynamic_cast sometimes be used as an alternative to typeid?
                What kind of object does the typeid operator return?

            ans:
                The "dynamic_cast" operator can be used instead of "typeid" when 
                    we want to determine the validity of a "polymorphic cast".

                    i.e. to check whether an object can be safely converted from one class type to another 
                    (polymorphic casting). 

                    If the conversion is successful, it means the object is compatible with the target type.


                The "typeid" operator returns a reference to a type_info object. 
                This object contains information about the 
                    type of the expression or object being examined.
*/



// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-

// ----  rev[10-Dec-2026]  ----


/*  Example 6: Rework "Example 4" in "ch13_07_rtti.cpp",  so that it uses "exception handling" to
                watch for an allocation failure within the generator() function.

            Version 2:
                Change the generator() function so that it uses the "nothrow" version of "new".
                Be sure to check for errors.
*/

/*  Following defines a simple class hierarchy for drawing shapes on the screen.

                At the top of the hierarchy is the abstract class "Shape", with four concrete subclasses: 
                    Line, 
                    Square, 
                    Rectangle, and 
                    NullShape. 
                    
                The generator() function "randomly creates an object" using rand() and returns a "pointer" to it.
                [Such a function is called an "object factory".]

                Inside main(), the program displays the "shape of each object", except for NullShape, which has no shape. 

                Because the objects are created randomly, their types "cannot be known in advance".
                Therefore, RTTI is needed to determine their actual types at "runtime".
*/

#include <iostream>
#include <cstdlib>
#include <typeinfo>

class Shape {
    public:
        virtual void example() = 0;
};

class Rectangle : public Shape {
    public:
        void example() {
            std::cout << "*****\n*   *\n*   *\n*****\n\n";
        }
};

class Triangle : public Shape {
    public:
        void example() {
            std::cout << "*\n* *\n*  *\n*****\n\n";
        }
};

class Line : public Shape {
    public:
        void example() {
            std::cout << "*****\n\n";
        }
};

class NullShape : public Shape {
    public:
        void example() { }
};


// --------  Old version  --------
// A factory for objects derived from Shape.
Shape * generator() {
    switch(rand()%4) {
        case 0: return new Line;
        case 1: return new Rectangle;
        case 2: return new Triangle;
        case 3: return new NullShape;
    }
    return NULL;
}


// --------  version 1  --------
// generator() using exception handling to check for an allocation failure.
Shape * generator() {
    try {
        switch(rand()%4) {
            case 0: return new Line;
            case 1: return new Rectangle;
            case 2: return new Triangle;
            case 3: return new NullShape;
        }
    }
    catch(std::bad_alloc ba) {
        return NULL;
    }
    return NULL;
}


// --------  version 2  --------
// generator() that use new(nothrow)
/*
Shape * generator() {
    switch(rand()%4) {
        case 0: return new(std::nothrow) Line;
        case 1: return new(std::nothrow) Rectangle;
        case 2: return new(std::nothrow) Triangle;
        case 3: return new(std::nothrow) NullShape;
    }
    if(temp) 
        return temp;
    else 
        return NULL;
} 
*/

// correction: use temp to store the returned pointer and check it with if-else:
Shape * generator() {
    Shape *temp = NULL;

    switch(rand()%4) {
        case 0: temp = new(std::nothrow) Line; break;
        case 1: temp = new(std::nothrow) Rectangle; break;
        case 2: temp = new(std::nothrow) Triangle; break;
        case 3: temp = new(std::nothrow) NullShape; break;
    }

    if(temp)
        return temp;
    else
        return NULL;
}


int main() {
    int i;
    Shape *p;

    for(i=0; i<10; i++) {
        p = generator();    // get next object
        std::cout << " class " << typeid(*p).name() << std::endl;

        // draw object only if it is not a NullShape
        if(typeid(*p) != typeid( NullShape ))
        p-> example();
    }

    return 0;
}








/* ----  Try with GPT  ----

3. Special Challenge: On your own, create a class hierarchy that has at its top an abstract
class called DataStruct. Create two concrete subclasses. Have one implement a stack, the
other a queue. Create a function called DataStructFactory() that has this prototype.
DataStruct * DataStructFactory ( char what );

Have DataStructFactory() create a stack if what is s and a queue if what is q. Return
a pointer to the object created. Demonstrate that your factory function works.

*/





// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-

Before proceeding, you should be able to correctly answer the following questions and do the
exercises.
1. What are the casting operators and what do they do?




2. What is type info?



3. What operator determines the type of an object?



4. Given this fragment, show how to determine whether p points to an object of Base or an
object of Derived.
class Base
{
virtual void f() {}
};
class Derived : public Base
{
};
int main ()
{
Base *p, b_ob ;
Derived d_ob ;
// ...



5. A dynamic cast succeeds only if the object being cast is a pointer to either an object of
the target type or an object from the target type. (Fill in the blank.)



6. Can a dynamic cast cast away const-ness?





















1. Here is a version of generator() that uses exception handling to check for an allocation
failure.
// Use exception handling to check for allocation failure .
Shape * generator ()
{
try
{
switch ( rand () % 4)
{
case 0:
return new Line ;
case 1:
return new Rectangle ;
case 2:
return new Triangle ;
case 3:
return new NullShape ;
}
}
catch ( bad_alloc ba)
{
return NULL ;
}
return NULL ;
}
2. Here is generator() recoded to use new(nothrow)
// Use new ( nothrow )
Shape * generator ()
{
switch ( rand () % 4)
{
case 0:
return new ( nothrow ) Line ;
case 1:
return new ( nothrow ) Rectangle ;
case 2:

return new ( nothrow ) Triangle ;
case 3:
return new ( nothrow ) NullShape ;
}
if( temp )
return temp ;
else
return NULL ;
}



