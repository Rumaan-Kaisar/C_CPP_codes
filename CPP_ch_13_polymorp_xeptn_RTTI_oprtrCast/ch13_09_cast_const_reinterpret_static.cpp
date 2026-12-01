				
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


    --------  static_cast  --------

    This operator performs a "non-polymorphic cast". Used for standard type conversions.
        For example, it can be used to cast a "base-class pointer" into a "derived-class pointer". 

    It can also be used for any standard conversion.
    No "run-time checks" are performed.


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



// ----  rev[30-Nov-2026]  ----

/* Example 2: Following program demonstrates const_cast.



   As you can see, x was modified by f() even though the parameter to f() was specified as a const pointer.
   It must be stressed that the use of const_cast to cast way const-ness is a potentially dangerous feature. Use it with care.

*/
void f( const int *p) {     int *v;
v = const_cast <int *> (p); // cast away const - ness 
*v = 100;   // now , modify object through v 
    }
int main(){     int x = 99;
cout << "x before call : " << x << endl ;
f(&x);
cout << "x after call : " << x << endl ;
return 0; } Output:
x before call: 99
x after call: 100



2. The following program demonstrates const cast.
// Demonstrate const_cast
# include <iostream >
using namespace std ;
void f( const int *p)
{
int *v;
// cast away const - ness
v = const_cast < int *> (p);
*v = 100; // now , modify object through v
}
int main ()
{
int x = 99;
cout << "x before call : " << x << endl ;
f(&x);
cout << "x after call : " << x << endl ;
return 0;
}
The output produced by this program is shown here.
x before call: 99
x after call: 100
As you can see, x was modified by f() even though the parameter to f() was specified as
a const pointer.
It must be stressed that the use of const cast to cast way const-ness is a potentially
dangerous feature. Use it with care.




/*  





   Example 3: The static_cast operator is essentially a substitute for the original cast operator. It simply performs a non-polymorphic cast. For example, the following casts a float into an int.
int main() {    int i; float f;
f = 199.22;
i = static_cast <int> (f);
cout << i;
return 0;}


*/  







3. The static cast operator is essentially a substitute for the original cast operator. It
simply performs a non-polymorphic cast. For example, the following casts a float into an
int.
// use static_cast
# include <iostream >
using namespace std ;
int main ()
{
int i;
float f;
f = 199.22;
i = static_cast <int > (f);
329TEACH YOURSELF
C++
cout << i;
return 0;
}


EXERCISES
1. Explain the rationale for const cast, reinterpret cast, and static cast.
2. The following program contains an error. Show how to fix it using a const cast.
# include <iostream >
using namespace std ;
void f( const double &i)
{
i = 100; // Error -- fix using const_cast
}
int main ()
{
double x = 98.6;
cout << x << endl ;
f(x);
cout << x << endl ;
return 0;
}
3. Explain why const cast should normally be reserved for special cases.
