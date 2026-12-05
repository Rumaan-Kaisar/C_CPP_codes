


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-





// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-

Mastery Skills Check
At this point you should be able to perform the following exercises and answer the questions.


/* Example 1: Describe the operation of "typeid".
                What header must you include in order to use "typeid"?

ans:
1. The typeid operator returns a reference to an object of the class type info that contains
type information.

2. You must include <typeinfo> that contains type information.
*/




/* Example 3: Along with the standard cast, C++ also has four casting operators. 
                Describe them and their usage?

ans:
3. The new casting operators are shown here:

Operator Purpose
dynamic cast Performs a polymorphic cast
reinterpret cast Converts one type of pointer into another
static cast Performs a "normal" cast
const cast Casts away const-ness
*/



/*  

/*
Example 1: What does the "typeid" operator do?
            Which header file is required?

Ans:
1. typeid returns information about a variable's or object's data type.
2. Include the <typeinfo> header to use it.
*/


/*
Example 3: What are the four C++ casting operators and their uses?

Ans:
1. dynamic_cast  – Safely converts types in polymorphic classes.
2. reinterpret_cast – Converts a pointer to another pointer type.
3. static_cast  – Performs standard type conversions.
4. const_cast   – Adds or removes const qualifiers.
*/




/*
Example 1: What does the "typeid" operator do?
            Which header file is required?

Ans:
1. typeid returns information about the data type of a variable or object.
2. Include the <typeinfo> header to use the typeid operator.
*/


/*
Example 3: What are the four C++ casting operators and their uses?

Ans:
1. dynamic_cast – Safely converts pointers or references between related
   polymorphic class types (usually used in inheritance).

2. reinterpret_cast – Converts a pointer or reference to a different
   type without changing the underlying data.

3. static_cast – Performs normal type conversions, such as converting
   an int to a float or between related class types.

4. const_cast – Adds or removes const or volatile qualifiers
   from a variable or pointer.
*/

Note: dynamic_cast requires a polymorphic class (a class with at least one virtual function) when used for runtime-checked downcasting.


*/





4. Complete the following partial program so that it reports which type of object has been
selected by the user.

# include <iostream >
# include <typeinfo >
using namespace std ;
class A

{
virtual void f() {}
};
class B : public A
{
};
int main ()
{
A *p, a_ob ;
B b_ob ;
C c_ob ;
int i;
cout << " Enter 0 for A objects , ";
cout << "1 for B objects or ";
cout << "2 for C objects .\n";
cin >> i;
if(i ==1)
p = &b-Ob;
else if(i ==2)
p = & c_ob ;
else
p = & a_ob ;
// report type of object selected by user
return 0;
}
5. Explain how dynamic cast can sometimes be an alternative to typeid.
6. What type of object is obtained by the typeid operator?



// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-

Cumulative Skills Check
This section checks how well you have integrated material in this chapter with that from the
preceding chapter.
1. Rework the program in Section 12.1, Example 4 so that it uses exception handling to
watch for an allocation failure within the generator() function.
2. Change the generator() function from Question 1 so that it uses the nothrow version
of new. Be sure to check for errors.
3. Special Challenge: On your own, create a class hierarchy that has at its top an abstract
class called DataStruct. Create two concrete subclasses. Have one implement a stack, the
other a queue. Create a function called DataStructFactory() that has this prototype.
DataStruct * DataStructFactory ( char what );

Have DataStructFactory() create a stack if what is s and a queue if what is q. Return
a pointer to the object created. Demonstrate that your factory function works.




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










# include <iostream >
# include <typeinfo >
using namespace std ;
class A
{
virtual void f() {}
};
class B : public A
{
};
class C : public B
{
};
int main ()
{
A *p, a_ob ;
B b_ob ;
C c_ob ;
int i;
cout << " Enter 0 for A objects , ";
cout << "1 for B objects or ";
cout << "2 for C objects .\n";
cin >> i;
if(i ==1)
p = & b_ob ;
else if(i ==2)
p = & c_ob ;
else
p = & a_ob ;
if( typeid (*p) == typeid (A))
cout << "A object ";
if( typeid (*p) == typeid (B))
cout << "B object ";
if( typeid (*p) == typeid (C))
cout << "C object ";

return 0;
}

5. 4. The dynamic cast operator can replace typeid in situations in which typeid is being
used to determine the validity of a polymorphic cast.


6. The typeid operator returns a reference to a type info object.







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



