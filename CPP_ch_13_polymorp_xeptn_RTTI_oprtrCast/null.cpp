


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















