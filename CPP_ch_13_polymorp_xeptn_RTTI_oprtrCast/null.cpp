


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-





// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-

Mastery Skills Check
At this point you should be able to perform the following exercises and answer the questions.
1. Describe the operation of typeid.
2. What header must you include in order to use typeid?
3. In addition to the standard cast, C++ defines four casting operators. What are they and
what are they for?
4. Complete the following partial program so that it reports which type of object has been
selected by the user.
# include <iostream >
# include <typeinfo >
using namespace std ;
class A
330RUN-TIME TYPE IDENTIFICATION AND THE CASTING OPERATORS
SKILLS CHECK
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
331TEACH YOURSELF
C++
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
