


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-


// ----  rev[24-Dec-2026]  ----

// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-

Before proceeding, you should be able to correctly answer the following questions and do the
exercises.






/* Example 1: consider following fragment, show how to determine whether-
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

// solution
4. if( typeid ( Derived ) == typeid (*p))
cout << "p points to derived object \n";
else
cout << "p points to a Base object \n";
 
 
*/



/*  

Here is your code with inline comments explaining each step:

```cpp
#include <iostream>
#include <typeinfo>
using namespace std;

class Base {
    virtual void f() {}  // Makes Base a polymorphic class, enabling runtime type identification (RTTI).
};

class Derived : public Base {
    // Derived publicly inherits Base.
};

int main() {
    Base *p, b_ob;  // p is a Base pointer; b_ob is an actual Base object.
    Derived d_ob;   // d_ob is an actual Derived object.

    // ...

    // Solution:
    if (typeid(Derived) == typeid(*p))
        // typeid(Derived) gives the type information of Derived.
        // typeid(*p) gives the actual runtime type of the object pointed to by p.
        // If both types match, p points to a Derived object.
        cout << "p points to derived object\n";
    else
        // If the types do not match, p points to a Base object
        // (assuming p points to either a Base or Derived object).
        cout << "p points to a Base object\n";

    return 0;
}
```

**Important notes:**

1. `typeid()` is an RTTI (Run-Time Type Information) operator in C++.
2. The `Base` class must be polymorphic (have at least one virtual function) for `typeid(*p)` to identify the actual derived object's type at runtime.
3. For this example, `p` must point to a valid object, such as `b_ob` or `d_ob`. An uninitialized or null pointer should not be dereferenced.
4. `typeid(*p)` returns the dynamic type of the object, whereas `typeid(p)` would return the pointer's static type (`Base*`).

**Example assignments:**

```cpp
p = &b_ob;  // p points to a Base object.
p = &d_ob;  // p points to a Derived object.
```

The comparison checks the actual object type, not merely the pointer type.

*/













