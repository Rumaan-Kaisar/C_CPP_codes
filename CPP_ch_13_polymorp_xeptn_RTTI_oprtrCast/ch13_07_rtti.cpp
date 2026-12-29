				
/*  ------------------------    RTTI: Runtime Type Identification    ------------------------

    RTTI Basics:
        RTTI identifies the "actual type" of an object at "run time".
        C++ uses RTTI when an object's exact type is unknown at compile time.

        In C, RTTI is generally not available as a built-in language feature 
            object types are typically determined at "compile time" instead of "run time".


    RTTI and Casting Operators:
        The "casting operators" gives safer, more controlled ways to cast. 

        One of the casting operators, dynamic_cast is directly related to RTTI
            dynamic_cast can perform "run-time type checking" (RTTI) when converting 
            "pointers" or "references" within a "polymorphic class hierarchy".



    ----------------    RTTI (run-time type identification)    ----------------

    RTTI is not found in "non-polymorphic languages" such as C. 
        We dont need RTTI for C, because the type of each object is known at "compile-time"
        (i.e., when the program is written). 


    In "polymorphic languages" such as C++, there can be situations in which-
        the type of an object is "unknown at compile-time" 
        because the precise nature of that object is not determined until the program is executed.
    
    For example:
        In C++, a base-class pointer can point to:
            - A base-class object.
            - An object of any derived class.

        This determination must be made at "run-time", using RRTI.



    --------  C++ Polymorphism  --------

    C++ implements polymorphism through:
        Class hierarchies.
        Virtual functions.
        Base-class pointers.



    --------  typeid: obtain an object's type  --------

    To obtain an object's type, use "typeid" and must include the header <typeinfo>.
    
    Common syntax:

                typeid(obj)

        Here "obj" is the object whose type you will be obtaining. 

        "typeid" returns a reference to an object of type "type_info" that describes 
            the type of object defined by "obj". 
        
        Another form accepts a "type name" as its argument:

                typeid(type_name)

            Used to obtain type information for "type comparisons".
            [returns a "type_info object" that describes the specified type]


    bad_typeid exception: 
        Because typeid is commonly applied to a dereferenced pointer (i.e., one to which the * operator has been applied), 
            a "special exception" has been created to handle the situation in which the pointer being dereferenced is "null". 

        In this case, typeid throws a "bad_typeid exception".



    --------  typeid with non-polymorphic class  --------

    typeid with non-polymorphic class:
        When typeid is applied to a "non-polymorphic class", the base type of the pointer or reference is obtained.

    It means that in C++, when you use "typeid" with a pointer or reference to a non-polymorphic class, 
        C++ determines the type from the "declared type" of the pointer or reference, 
        "not the actual type" of the object it points to or refers to.

    In C++, when you apply the typeid operator to a non-polymorphic class (a class that has no virtual functions), 
        the compiler determines the type at "compile-time" rather than runtime.

        Because the evaluation happens at compile-time, typeid cannot look at the actual object sitting in memory.
        Instead, it strictly looks at the declared (static) type of the pointer or reference you are using.



    --------  Members of the "type_info"  --------

    Members of the "type_info" Class:
    
        bool operator==(const type_info &ob);
        bool operator!=(const type_info &ob);
        bool before(const type_info &ob);
        const char*name();


            Member          Purpose
            
            operator==()    Checks whether two types are the same.
            operator!=()    Checks whether two types are different.
            before()        Checks the relative order of two types.
            name()          Returns a pointer to the type's name.


        The overloaded "==" and "!=" provide for the "comparison of types". 

        before() is used for "type ordering"; 
            its result has no relationship to inheritance or class hierarchies (i.e. internal use only).
            returns "true" if the invoking object is before the object used as a parameter in collation order.

        The name() function returns a pointer to the name of the type.



    --------  RTTI with Base-Class Pointers  --------

    The most important use of typeid is- its application through a pointer of a "polymorphic base".
    "typeid" can identify at "run-time" the actual object type that is being pointed to by a polymorphic base-class pointer.

    If the base class is polymorphic (has at least one virtual function),
        "typeid" will automatically return the type of the actual object being pointed to,
        which can be a "base object" or a "derived object" from that base.
        [Note: A "base pointer" can point to a "base object" or any "derived object" from that base.]

        Example:
            typeid(*ptr)

    

    --------  RTTI with "references"  --------

    The same RTTI rule applies to "references":
        When "typeid" is applied to a "reference" to an object of a "polymorphic class", 
        it will return the type of the object actually being referred to, which can be of a derived type.

        This is especially useful when objects are passed to functions by reference.


    Note:
        RTTI is not common in every program. 
        However, when you are working with polymorphic types, 
            it allows you to know what type of object is being operated upon in any given situation.
*/




/* Example 1: Following program demonstrates type_id. 
                It first obtains type information about "int".
                It then displays the types of objects pointed to by p, which is a pointer of type BaseClass.
*/

#include <iostream>
#include <typeinfo>

class BaseClass {   
    virtual void f(){  }      // make BaseClass polymorphic
    // ...
};

class Derived1 : public BaseClass{
    // ...
};

class Derived2 : public BaseClass{
    // ...  
};


int main(){
    int num;
    BaseClass *p, baseob;
    Derived1 ob1;
    Derived2 ob2;
    
    // First, display type name of a built -in type.
    std::cout << "Typeid of num is " <<  typeid(num).name() << std::endl;

    // Demonstrate typeid with polymorphic types.
    p = &baseob;
    std::cout << "p is pointing to an object of type " << typeid(*p).name() << std::endl;

    p = &ob1;
    std::cout << "p is pointing to an object of type " << typeid(*p).name() << std::endl;

    p = &ob2;
    std::cout << "p is pointing to an object of type " << typeid(*p).name() << std::endl;

    return 0;
}


/*  Output [may vary depending on compiler]:
        
            Typeid of i is int
            p is pointing to an object of type class BaseClass
            p is pointing to an object of type class Derived1
            p is pointing to an object of type class Derived2

        Note: 
            it may shows int as "i", float as "f"

    when "typeid" is applied to a "base pointer" of a polymorphic type, 
        the type of object pointed to will be determined at "run time", 
        as the output produced by the program shows.
    
    Now try to comment out the virtual function f() in BaseClass and observe the results.

    Note on "type abbreviation":
        For an int variable in C++, typeid(num).name() typically returns "i" on 
        common compilers like GCC and Clang (using the Itanium C++ ABI), 
        or "int" on Microsoft Visual C++ (MSVC).
*/




/*  ----------------    abbreviation code for built-in types in C++    ----------------

    There are many more fundamental types in C++.
    Because GCC/Clang "compresses" them using "name mangling", each type gets its own specific abbreviation code, 
        while MSVC spells out the full name.


    GCC / Clang type codes:

    | ------------------------------------ |
    | C++ type             | Mangling code |
    | -------------------- | ------------- |
    | int                  |  i            |
    | float                |  f            |
    | double               |  d            |
    | char                 |  c            |
    | short                |  s            |
    | long                 |  l            |
    | bool                 |  b            |
    | void                 |  v            |
    | unsigned int         |  j            |
    | unsigned long        |  m            |
    | long long            |  x            |
    | unsigned long long   |  y            |
    | signed char          |  a            |
    | unsigned char        |  h            |
    | unsigned short       |  t            |
    | ------------------------------------ |


    --------  Modified Types (Pointers & References)   --------
    
    When you add pointers (*) or arrays, GCC/Clang stacks these abbreviations together:
        - int* becomes "Pi" (Pointer to int)
        - const int becomes "Ki" (constant int)
        - int& becomes "Ri" (Reference to int)

    pointer and reference codes:

    | ---------------------------------- |
    | C++ type           | Mangling code |
    | ------------------ | ------------- |
    | int*               |  Pi           |
    | const int          |  Ki           |
    | const int*         |  PKi          |
    | int&               |  Ri           |
    | int&&              |  Oi           |
    | int const* const   |  KPKi         |
    | ---------------------------------- |


    The prefixes mean:

        `P` — pointer
        `R` — lvalue reference
        `O` — rvalue reference
        `K` — `const`

    Note: MSVC does not use the Itanium ABI's single-letter type encodings. It uses its own decorated-name format, which is different.
*/




/*  Example 2 (When objects are passed to functions by reference):

                As stated above, 
                    When typeid is used with a reference to a polymorphic base class, 
                    it returns the actual object's type.

                In the following program, 
                    the function WhatType() declares a "reference parameter" to objects of type "BaseClass".

                i.e. the function WhatType() accepts references to BaseClass objects or its derived classes. 
                Using typeid on this parameter returns the actual type of the object passed.
*/

#include <iostream>
#include <typeinfo>

class BaseClass {
    virtual void f(){  }      // make BaseClass polymorphic
    // ...
};

class Derived1 : public BaseClass{
    // ...
};
class Derived2 : public BaseClass{
    // ...
};


// Demonstrate typeid with a reference parameter.
void WhatType( BaseClass &ob ){
    std::cout << "ob is referencing an object of type " << typeid(ob).name() << std::endl;
}    


int main(){
    BaseClass baseob;
    Derived1 ob1;
    Derived2 ob2;

    WhatType(baseob);
    WhatType(ob1);
    WhatType(ob2);

    return 0;
}

/*  Output:
        ob is pointing to an object of type class BaseClass
        ob is pointing to an object of type class Derived1
        ob is pointing to an object of type class Derived2

  Output in GCC:
        ob is referencing an object of type 9BaseClass
        ob is referencing an object of type 8Derived1
        ob is referencing an object of type 8Derived2


    Why you see "9BaseClass" instead of class "BaseClass"?

        The difference between the expected output and the actual output you are seeing 
            comes down to "compiler implementation" and "name mangling".

        If you are compiling with GCC or Clang, they return a "mangled name". 
        In this scheme, a number is prepended to represent the length of the class name string.

        "9BaseClass" means a class name consisting of 9 characters (BaseClass).
        "8Derived1" means a class name consisting of 8 characters (Derived1).
*/




/* Example 2 using demangle():
                If you are using GCC or a compatible compiler, you can use the "abi::__cxa_demangle()" function 
                to convert the compiler's type-name representation into a more readable form. 

            Note:
                "abi::__cxa_demangle()"" is a GCC/Clang-oriented solution, not a standard C++ feature.
                It is not portable to every C++ compiler.
*/

#include <iostream>
#include <typeinfo>
#include <cxxabi.h>
#include <cstdlib>

class BaseClass {
    virtual void f(){  }      // make BaseClass polymorphic
    // ...
};

class Derived1 : public BaseClass{
    // ...
};
class Derived2 : public BaseClass{
    // ...
};

// Demonstrate typeid with a reference parameter. And using demangle()
void WhatType(BaseClass& ob) {
    int status;

    char* demangled = abi::__cxa_demangle(
        typeid(ob).name(), nullptr, nullptr, &status
    );

    if (status == 0) {
        std::cout << "ob is referencing an object of type "
                  << demangled << std::endl;
    }

    std::free(demangled);
}


int main() {
    BaseClass baseob;
    Derived1 ob1;
    Derived2 ob2;

    WhatType(baseob);
    WhatType(ob1);
    WhatType(ob2);

    return 0;
}




/* Example 3 (Demonstrate == and != relative to typeid):
                Since the "type_info" object returned by "typeid" overloads the  ==  and !=  operators, 
                this too is easy to know whether the type of one object "matches" that of another. 
                Following program demonstrates the use of these operators.
*/

#include <iostream>
#include <typeinfo>

class X {
    virtual void f(){}
};

class Y {
    virtual void f(){}
};


int main(){
    X x1, x2;
    Y y1;

    if( typeid(x1) == typeid(x2) )  std::cout << "x1 and x2 are same types \n";
    else std::cout << "x1 and x2 are different types \n";

    if( typeid(x1) != typeid(y1) )  std::cout << "x1 and y1 are different types \n";
    else std::cout << "x1 and y1 are same types \n";

    return 0;
}

/*  output:
        x1 and x2 are same types
        x1 and y1 are different types    
*/




/*  Example 4: Although the previous examples show how to use typeid, they don't demonstrate its full potential 
                because the types are known at compile time. 
                
                The next program is different: 
                    it defines a simple class hierarchy for drawing shapes on the screen.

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


/* Sample output:

        class 9NullShape
        class 8Triangle
        *
        * *
        *  *
        *****

        class 9Rectangle
        *****
        *   *
        *   *
        *****

        class 9NullShape
        class 9Rectangle
        *****
        *   *
        *   *
        *****

        class 9NullShape
        class 8Triangle
        *
        * *
        *  *
        *****

        class 4Line
        *****

        class 9Rectangle
        *****
        *   *
        *   *
        *****

        class 9Rectangle
        *****
        *   *
        *   *
        *****
*/




/* Example 5: The "typeid" operator can be used with "template classes".
                Consider a program that creates a "hierarchy of template classes" to store values.
                ["Num" as base template, Square, SqrRoot as derived templates from "Num".]

                Each class has a virtual function called get_val() that returns a value.

                Different classes calculate and return different values:
                    Num:     Returns the value of the number itself.
                    Square:  Returns the square of the number.
                    SqrRoot: Returns the square root of the number.

                The generator() function creates objects derived from the "Num class".
                The "typeid" operator identifies the "actual type of object" created by the generator() function.
*/

#include <iostream>
#include <typeinfo>
#include <cmath>
#include <cstdlib>

template <class T> class Num {
    public:
        T x;
        Num(T i) { x = i; }
        virtual T get_val() { return x; }
};

template <class T> class Square : public Num <T> {
    public:
        Square(T i) : Num <T>(i) {}
        T get_val() { 
            return (this->x)*(this->x); // Do not use 'return x*x;'
        }
};

template <class T> class Sqr_root : public Num <T> {
    public:
        Sqr_root(T i) : Num <T>(i) {}
        T get_val() { 
            return sqrt( (double)this->x ); // Do not directly use "sqrt((double)x);"
        }
};


// A Random selection factory for objects derived from Num : for run-time selection.
// the factory return Num<double>*, i.e. returns a pointer to Num<double>
Num <double> *generator() {
    switch(rand()%2) {
        case 0: return new Square <double> ( rand()%100 );      // Square<double> object type
        case 1: return new Sqr_root <double > ( rand () % 100); // Sqr_root<double> object type
    }
    return NULL;
}


int main() {
    Num <double> ob1(10), *p1;
    Square <double> ob2(100.0);
    Sqr_root <double> ob3(999.2) ;
    int i;

    std::cout << typeid(ob1).name() << std::endl;
    std::cout << typeid(ob2).name() << std::endl;
    std::cout << typeid(ob3).name() << std::endl;

    if(typeid(ob2) == typeid(Square <double>)) std::cout << "is Square <double>\n";
    p1 = & ob2 ;

    if(typeid(*p1) != typeid(ob1)) std::cout << " Value is: " << p1->get_val();
    std::cout << "\n\n";

    std::cout << "Now , generate some Objects .\n";

    for(i =0; i<10; i++) {
        p1 = generator(); // get next object
        if(typeid(*p1) == typeid(Square <double>)) std::cout << " Square object : ";
        if(typeid(*p1) == typeid(Sqr_root <double>)) std::cout << " Sqr_root object : ";
        std::cout << " Value is: " << p1 -> get_val ();
        std::cout << std::endl;
    }

    return 0;
}


/*  --------  using spaces in template object creation  --------

    you do not need spaces between them. But both are valid C++

        return new Square<double>(rand() % 100);
        or
        return new Square <double> (rand() % 100);
        or
        return new Square<double> (rand() % 100);


    --------  Reason why without "this->" the code will not compile  --------

    Reason : https://goo.gl/s0cazE
            (https://stackoverflow.com/questions/7908248/in-a-templated-derived-class-why-do-i-need-to-qualify-base-class-member-names-w)

    Remedy : https://goo.gl/6lw2sJ
            (https://stackoverflow.com/questions/11405/gcc-issue-using-a-member-of-a-base-class-that-depends-on-a-template-argument)


    Reason:
        Consider a template class Derived with a template base class:

            template <typename T> class Base {
                public: int d;
            };

            template <typename T> class Derived : public Base<T>{
                void f(){
                    this->d = 0;
                }
            };

        "this" has type Derived<T>, a type which depends on T. 
        So "this" has a dependent type. So "this->d" makes d a dependent name. 
        
        Dependent names are looked-up in the context of the template definition as non-dependent names 
            and in the context of instantiation.

        Without "this->", the name d would only be looked-up as a non-dependent name, and not be found.


    Alternative way:
    Another solution is to declare d in the template definition itself:

        template <typename T> class Derived : public Base<T> {
            using Base::d; 
            void f(){
                d = 0;
            }
        };


    Output using GCC:

        3NumIdE
        6SquareIdE
        8Sqr_rootIdE
        is Square <double>
        Value is: 10000

        Now , generate some Objects .
        Sqr_root object :  Value is: 9.27362
        Sqr_root object :  Value is: 3.87298
        Sqr_root object :  Value is: 5.91608
        Square object :  Value is: 8464
        Sqr_root object :  Value is: 4.58258
        Square object :  Value is: 729
        Square object :  Value is: 3481
        Sqr_root object :  Value is: 5.09902
        Square object :  Value is: 676
        Square object :  Value is: 1296
*/




/*  Example 6: 
                a)  Why is RTTI necessary in C++?
                b)  Try experiment from "Example 1". What output do you get when base isn't polymorphic?
                
                c)  Is this code correct?
    
                        std::cout << typeid(float).name();

            ans:
                a.  RTTI is necessary because we cannot always know the actual type of an
                    object pointed to by a "base class pointer or reference" at "compile time".
                    for those cases we need to wait for "runtime".

                b. When BaseClass is not polymorphic, the output is:

                        Typeid of num is i
                        p is pointing to an object of type 9BaseClass
                        p is pointing to an object of type 9BaseClass
                        p is pointing to an object of type 9BaseClass

                Note:
                    To make BaseClass non-polymorphic, simply comment out or remove the virtual function:

                    class BaseClass {
                        // virtual void f() {}  // Makes BaseClass polymorphic
                    };

                c. Yes, the code is correct.
*/




/* Example 7: 

            a)  Given following fragment, how would you determine whether p is pointing to a D2 object.

                class B {
                    virtual void f() {}     // making the class polymorphic
                };

                class D1 : public B {
                    void f() {}
                };

                class D2 : public B {
                    void f() {}
                };

                int main () {
                    B *p;
                    // ...
                }


            b)  Assuming the "Num class" from Example 5, is the following expression true or false?

                typeid(Num <int>) == typeid (Num <double>)


            ans:
                a.  if( typeid (*p) == typeid (D2)) ...

                b.  False. 
                    Although the "same template class" is used, 
                    the "type of data" used by each version is different.
*/




/* Example 8: What does the "typeid" operator do? Describe.
                Which header file is required in order to use "typeid"?

            ans:
                typeid returns information about the data type of a variable or object.
                It returns a reference to an object of the class "type_info" that contains type information.

                We must include <typeinfo> header that contains type information.
*/




/* Example 9: Complete the program to identify the type of object selected by the user. 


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




/*  Example 10: Rework "Example 4" in "ch13_07_rtti.cpp",  so that it uses "exception handling" to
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




/*  Example 11: Create a class hierarchy that has at its top an abstract class called DataStruct. 
                Then create two concrete subclasses to implement stack and queue. 
                Create a function called DataStructFactory() that has this prototype.

                    DataStruct * DataStructFactory( char what );

                Have DataStructFactory() create- 
                    a stack if "what" is "s" and 
                    a queue if "what" is "q". 
    
                Return a pointer to the object created. 
    
                
                Use "Example 4 from ch13_03_polymorphism.cpp" and "Shape program above (Example 4, ch13_07_rtti.cpp)"


                Example 4 in ch13_03_polymorphism.cpp, the class hierarchy is:

                        list
                    (Abstract)
                            |
                    -----------------
                    |       |       |
                queue   stack   sorted
                (Concrete)(Concrete)(Concrete)


                In our new program, we simply replaced "list" with "DataStruct" 
                    and kept only two derived classes: Stack and Queue.

                New class hierarchy:

                    DataStruct
                    (Abstract)
                        |
                    -------------
                    |           |
                    Stack        Queue
                (Concrete)   (Concrete)
*/

#include <iostream>
#include <cstdlib>

// now we'll use "DataStruct" instead of "list" class
class DataStruct {
    public:
        DataStruct *head;     // first node
        DataStruct *tail;     // last node
        DataStruct *next;     // next node

        int num;              // stored value

        DataStruct() { head = tail = next = NULL; }

        // pure virtual functions
        virtual void store(int i) = 0;
        virtual int retrieve() = 0;

        virtual ~DataStruct() { }  // virtual destructor
};


// Stack class
class Stack : public DataStruct {
    public:
        void store(int i);
        int retrieve();
};


// Queue class
class Queue : public DataStruct {
    public:
        void store(int i);
        int retrieve();
};


// ----- Stack operations -----

void Stack::store(int i) {
    // push at top (LIFO)

    DataStruct *item;       // new node
    item = new Stack;

    if(!item) {
        std::cout << "Allocation error.\n";
        exit(1);
    }

    item->num = i;          // save value

    // put on front of list for stack-like operation
    if(head) item->next = head;     // link old top
    head = item;    // new top

    if(!tail) tail = head;  // first node
}


int Stack::retrieve() {
    // pop from top

    int i;
    DataStruct *p;

    if(!head) {
        std::cout << "List empty.\n";
        return 0;
    }

    // remove from start of list
    i = head->num;        // get value
    p = head;             // old top
    head = head->next;    // move top

    if(!head) tail = NULL;  // update tail if list becomes empty

    delete p;

    return i;
}


// ----- Queue operations -----

void Queue::store(int i) {
    // insert at rear (FIFO)

    DataStruct *item;       // new node
    item = new Queue;

    if(!item) {
        std::cout << "Allocation error.\n";
        exit(1);
    }

    item->num = i;          // save value

    // put on end of list
    if(tail) tail->next = item; // link last node
    tail = item;                // update rear
    item->next = NULL;

    if(!head) head = tail;  // first node
}


int Queue::retrieve() {
    // remove from front

    int i;
    DataStruct *p;

    if(!head) {
        std::cout << "List empty.\n";
        return 0;
    }

    // remove from start of list
    i = head->num;      // get value
    p = head;           // old front
    head = head->next;  // move front

    if(!head) tail = NULL;  // update tail if list becomes empty

    delete p;       // free memory

    return i;
}


/*
    Stack: insert front, remove front
    Queue: insert rear, remove front
*/


// ----- Factory function -----

DataStruct * DataStructFactory(char what) {

    if(what == 's')
        return new Stack;       // create Stack object

    else if(what == 'q')
        return new Queue;       // create Queue object

    else
        return NULL;            // invalid character
}


// ----- Main function -----

int main() {
    DataStruct *p;      // base-class pointer

    // Stack demo
    p = DataStructFactory('s');

    if(p) {
        p->store(1);
        p->store(2);
        p->store(3);

        std::cout << "Stack: ";

        std::cout << p->retrieve();
        std::cout << p->retrieve();
        std::cout << p->retrieve();

        std::cout << '\n';

        delete p;       // free Stack object
    }


    // Queue demo
    p = DataStructFactory('q');

    if(p) {
        p->store(1);
        p->store(2);
        p->store(3);

        std::cout << "Queue: ";

        std::cout << p->retrieve();
        std::cout << p->retrieve();
        std::cout << p->retrieve();

        std::cout << '\n';

        delete p;       // free Queue object
    }

    return 0;
}


/*  --------  Changes made from the original program  --------

    * "list" renamed to "DataStruct"
    * "queue" and "stack" renamed to "Queue" and "Stack"
    * Added DataStructFactory(char what): 
        DataStructFactory() is conceptually very similar to generator() in our previous program "Shape".
        Creates a Stack for 's' and a Queue for 'q'.
        It changed object creation in main(): Instead of directly creating objects, we use the factory function.

    * Added virtual ~DataStruct(): Ensures proper destruction through the base-class pointer.
    * Updated tail in retrieve functions: Sets it to NULL when the last node is removed.

    The most important concept demonstrated here is that a base-class pointer (DataStruct *p) 
    can point to either a "Stack" or "Queue" object, and 
    virtual functions ensure that the correct implementation of store() and retrieve() is called.



    --------  factory function used in "Shape" and "DataStruct"  --------

    // factory function used in "Shape"

    Shape * generator() {
        switch(rand()%4) {
            case 0: return new Line;
            case 1: return new Rectangle;
            case 2: return new Triangle;
            case 3: return new NullShape;
        }
        return NULL;
    }


    // factory function used in "DataStruct"

    DataStruct * DataStructFactory(char what) {

        if(what == 's')
            return new Stack;

        else if(what == 'q')
            return new Queue;

        else
            return NULL;
    }


    Both demonstrate "factory functions" and "runtime polymorphism" in C++.

    | generator()                                   | DataStructFactory()           |
    | --------------------------------------------- | ----------------------------- |
    | Returns Shape *                               | Returns DataStruct *          |
    | Creates Line, Rectangle, Triangle, etc.       | Creates Stack or Queue        |
    | Uses rand() to select a class                 | Uses what to select a class   |
    | Returns a base-class pointer                  | Returns a base-class pointer  |


    The main difference:
        generator() selects an object randomly, whereas 
        DataStructFactory() selects an object according to the character supplied by the user/program.

*/




/* Example 12:   What is type_info?
                What operator determines the type of an object?

            ans:
                "typeid" operator determines the type of the object
                Where type_info is a "class" that "encapsulates information" about a data type.
                A reference to a "type_info object" is returned by the "typeid" operator.
*/




/* Example 13: consider following fragment, show how to determine whether-
                "p" points to an object of "Base" or an object of "Derived".

                        class Base {
                            virtual void f() {}
                        };

                        class Derived : public Base {
                        };

                        int main() {
                            Base *p, b_ob;
                            Derived d_ob;
                            // ...

                            return 0;
                        }
*/

#include <iostream>
#include <typeinfo>

class Base {
    virtual void f() {}  // Makes Base a polymorphic class, enabling RTTI.
};

class Derived : public Base {
    // Derived publicly inherits Base.
};

int main() {
    Base *p, b_ob;  // p is a Base pointer; b_ob is an actual Base object.
    Derived d_ob;   // d_ob is an actual Derived object.

    // ...
    // p = &b_ob;   // p points to a Base object.
    p = &d_ob;  // p points to a Derived object.

    // Solution:
    if (typeid(Derived) == typeid(*p))
        // typeid(Derived) gives the type information of Derived.
        // typeid(*p) gives the "actual runtime type" of the object pointed to by p.
        // If both types match, p points to a Derived object.
        std::cout << "p points to derived object\n";
    else
        // If the types do not match, p points to a "Base" object
        // (assuming p points to either a "Base" or "Derived" object).
        std::cout << "p points to a Base object\n";

    return 0;
}

// The comparison checks the actual object type, not merely the pointer type.


/*  Notes:
        typeid() is an RTTI operator in C++.

        The "Base" class must be polymorphic (have at least one virtual function) for 
            "typeid(*p)" to identify the actual derived object's type at runtime.

        For this example, "p" must point to a valid object, such as "b_ob" or "d_ob". 
            An uninitialized or null pointer should not be dereferenced.

        typeid(*p) returns the dynamic type of the object,  whereas 
        typeid(p) would return the pointer's static type ("Base*").
*/


