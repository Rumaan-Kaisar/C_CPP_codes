				
/*  ------------------------    C++ casting operators: const_cast, reinterpret_cast and static_cast    ------------------------

    General forms of other three casting operators are:

        const_cast <target_type> (expr)
        reinterpret_cast <target_type> (expr)
        static_cast <target_type> (expr)

        target_type: 
            specifies the target type of the cast 
        
        expr: 
            is the expression being cast into the new type.


    --------  const_cast  --------

    This operator is used to explicitly override "const" and/or "volatile" in a CAST.
    The most common use of const_cast is to remove "const-ness".
    The target_type must be the same as the source type, except for const or volatile attributes.

    Use const_cast with care, 
        beacause to cast way const-ness is a potentially DANGEROUS feature.


    --------  static_cast  --------

    This operator performs a "non-polymorphic cast". Used for standard type conversions.
        For example, it can be used to cast a "base-class pointer" into a "derived-class pointer". 

    It can also be used for any standard conversion.
    No "run-time checks" are performed.

    "static_cast" is essentially a substitute for the original "cast" operator.
        It simply performs a non-polymorphic cast. 


    --------  reinterpret_cast  --------

    Changes one pointer type into another (mainly different, pointer type).
    Used to convert between incompatible pointer types.
    Can convert a pointer into an integer and vice versa.
    Mainly used for low-level type reinterpretation.


    Note: 
        Only const_cast can remove const or volatile qualifiers.
        That is, neither dynamic_cast, static_cast, nor reinterpret_cast can alter the const-ness of an object.
*/




/* Example 1: Following program demonstrates the use of reinterpret_cast.
                Here reinterpret_cast converts the "pointer p" into an "integer".
                This conversion represents a fundamental type change and is a good use of reinterpret_cast.
*/

#include <iostream>

int main() {
    int i;
    char *p = " This is a string ";

    // won't work !!!!
    i = reinterpret_cast <int>(p);  // cast pointer to integer
    std::cout << i;

    return 0;
}

// error:   cast from 'char*' to 'int' loses precision
//          use intptr_t

// version 2

#include <iostream>
#include <cstdint>

int main() {
    int i;
    char *p = " This is a string ";

    // works !!!
    i = reinterpret_cast<std::intptr_t>(p);
    std::cout << i;

    return 0;
}



/* --------  intptr_t  --------

    intptr_t is a signed integer type in C and C++ guaranteed to be wide enough 
        to hold a memory pointer (void *) without losing data. 

    Any valid pointer can be converted to intptr_t and safely cast back to the original pointer.

    What is intptr_t?
        - Defined in <cstdint>.
        - Signed integer type.
        - Specifically designed to hold a converted object pointer.
        - Its size depends on the platform.
*/




/* Example 2: Following program demonstrates const_cast.

                Notice, x was modified by f() even though the parameter to f() was specified as a const pointer.

            Output:
                x before call: 99
                x after call: 100
*/

#include <iostream>

void f(const int *p) {
    int *v;

    // cast away const-ness
    v = const_cast <int *>(p);
    *v = 100;   // now, modify object through v
}


int main() {
    int x = 99;

    std::cout << "x before call : " << x << std::endl;
    f(&x);
    std::cout << "x after call : " << x << std::endl;

    return 0;
}




/* Example 3: static_cast is simply performs a non-polymorphic cast.
                Just like the original "cast" operator.

                For example, the following casts a "float" into an "int".
*/

#include <iostream>

int main() {
    int i;
    float f;

    f = 199.22;
    i = static_cast <int>(f);   // float to int cast
    std::cout << i;

    return 0;
}



// ----  rev[03-Dec-2026]  ----


/* Example 4: Explain why we use const_cast, reinterpret_cast, and static_cast in C++.

            ans:
                These casting operators provide safer, more explicit ways to perform casts.
                
                const_cast:         Adds or removes const or volatile.
                reinterpret_cast:   Converts one pointer or data type into another unrelated type.
                static_cast:        Performs safe, compile-time type conversions.
*/

EXERCISES


/* Example 5: Following program contains an error. Show how to fix it using a const_cast. 


                #include <iostream>

                void f(const double &i) {
                    i = 100; // Error -- fix using const_cast
                }

                int main() {
                    double x = 98.6;

                    std::cout << x << std::endl;
                    f(x);
                    std::cout << x << std::endl;

                    return 0;
                }
*/

#include <iostream>

void f(const double &i) {
    i = 100; // Error -- fix using const_cast
}

int main() {
    double x = 98.6;

    std::cout << x << std::endl;
    f(x);
    std::cout << x << std::endl;

    return 0;
}




3. Explain why const cast should normally be reserved for special cases.




2. # include <iostream >
using namespace std ;
void f( const double &i)
{
double &v = const_cast < double &> (i);
v = 100.0;
}
int main ()
{
double x = 98.6;
cout << x << endl ;
f(x);
cout << x << endl ;
return 0;
}


3. Since const cast overrides the const specifier, it allows unexpected modifications to
objects.

