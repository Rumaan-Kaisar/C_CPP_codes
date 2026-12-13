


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







// ----  rev[10-Dec-2026]  ----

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





/* 5. A dynamic cast succeeds only if the object being cast is a pointer to either an object of
the target type or an object ________ from the target type. (Fill in the blank.)

5. The missing word is "derived."


6. Can a dynamic cast cast away const-ness?

6. No.
 */





#include <iostream>
#include <cstdlib>

class list{
    public:
        list *head;     // first node
        list *tail;     // last node
        list *next;     // next node

        int num;        // stored value

        list(){ head = tail = next = NULL; }

        // pure virtual functions
        virtual void store(int i) = 0;
        virtual int retrieve() = 0;
};


// Queue class
class queue : public list {
    public:
        void store(int i);
        int retrieve();
};


// Stack class
class stack : public list {
    public:
        void store(int i);
        int retrieve();
};


// sorted list class
class sorted : public list {
    public:
        void store(int i);
        int retrieve();
};


// ----- Queue operations -----

void queue::store(int i){
    // insert at rear (FIFO)

    list *item;            // new node
    item = new queue;

    if(!item){
        std::cout << "Allocation error.\n";
        exit(1);
    }

    item->num = i;         // save value

    // put on end of list
    if(tail) tail->next = item; // link last node
    tail = item;                // update rear
    item->next = NULL;

    if(!head) head = tail;      // first node
}


int queue::retrieve(){
    // remove from front

    int i;
    list *p;

    if(!head){
        std::cout << "List empty.\n";
        return 0;
    }

    // remove from start of list
    i = head->num;        // get value
    p = head;             // old front
    head = head->next;    // move front
    delete p;             // free memory

    return i;
}


// ----- Stack operations -----

void stack::store(int i){
    // push at top (LIFO)

    list *item;         // new node
    item = new stack;

    if(!item){
        std::cout << "Allocation error.\n";
        exit(1);
    }

    item->num = i;        // save value

    // put on front of list for stack - like operation
    if(head) item->next = head; // link old top
    head = item;                // new top

    if(!tail) tail = head;      // first node
}


int stack::retrieve(){
    // pop from top

    int i;
    list *p;

    if(!head){
        std::cout << "List empty.\n";
        return 0;
    }

    // remove from start of list
    i = head->num;        // get value
    p = head;             // old top
    head = head->next;    // move top
    delete p;             // free memory

    return i;
}

/*
    Queue: insert rear, remove front
    Stack: insert front, remove front
*/


// ----- sorted list operations -----

void sorted::store(int i) {
    list *item;
    list *p, *p2;

    item = new sorted;  // create new node

    if(!item){
        std::cout << "Allocation error.\n";
        exit(1);
    }

    item->num = i;  // store value in node

    // search correct position for ascending order
    p = head;
    p2 = NULL;
    // insert in middle or beginning
    while(p){
        // found larger value -> insert before it
        if(p->num > i) {
            item->next = p;     // link previous node if not first node
            if(p2) p2->next = item;     // not 1st element
            if(p==head) head = item;    // update head if inserted at front
            break;
        }
        // move to next node
        p2 = p;
        p = p->next;
    }


    // insert at end if no larger element found
    if(!p) {
        if(tail) tail->next = item;
        tail = item;
        item->next = NULL;
    }

    if(!head) head = item;  // first element in list
}


int sorted::retrieve() {
    int i;
    list *p;

    // check for empty list
    if(!head) {
        std::cout << " List empty .\n";
        return 0;
    }

    // remove from start of list, i.e. remove first node (smallest value)
    i = head->num;
    p = head;
    head = head->next;
    delete p;   // free old node
    return i;
}


int main(){
    list *p;      // base-class pointer

    // Queue demo
    queue q_ob;
    p = &q_ob;

    p->store(1);
    p->store(2);
    p->store(3);

    std::cout << "Queue: ";

    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << p->retrieve();

    std::cout << '\n';

    // Stack demo
    stack s_ob;
    p = &s_ob;

    p->store(1);
    p->store(2);
    p->store(3);

    std::cout << "Stack: ";

    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << p->retrieve();

    std::cout << '\n';

    // sorted list demo
    sorted sorted_ob;
    p = &sorted_ob;

    p->store(4);
    p->store(1);
    p->store(3);
    p->store(9);
    p-> store (5);

    std::cout << "Sorted : ";
    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << p->retrieve();
    std::cout << '\n';

    return 0;
}



/*  

first program, the class hierarchy is:

          list
       (Abstract)
            |
     -----------------
     |       |       |
   queue   stack   sorted
  (Concrete)(Concrete)(Concrete)

  - list – Abstract base class containing common linked-list members (head, tail, next, num) and pure virtual functions (store() and retrieve()).
- queue – Derived class implementing FIFO operations.
- stack – Derived class implementing LIFO operations.
- sorted – Derived class implementing ascending-order insertion and retrieval.

In our new program, we simply replaced list with DataStruct and kept only two derived classes: Stack and Queue.

New class hierarchy:

       DataStruct
       (Abstract)
           |
      -------------
      |           |
    Stack        Queue
  (Concrete)   (Concrete)

  - DataStruct replaces list and provides the common linked-list members (head, tail, next, num).
- Stack and Queue inherit from DataStruct.
- DataStructFactory() creates either a Stack or Queue object.
So, there is no separate list class in the new program.



*/


#include <iostream>
#include <cstdlib>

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
    if(head) item->next = head;
    head = item;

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
    i = head->num;
    p = head;
    head = head->next;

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
    if(tail) tail->next = item;
    tail = item;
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
    i = head->num;
    p = head;
    head = head->next;

    if(!head) tail = NULL;  // update tail if list becomes empty

    delete p;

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


Changes made from the original program
1. list renamed to DataStruct: This is now the abstract base class.
2. queue and stack renamed to Queue and Stack: These are the two concrete subclasses.
3. Added DataStructFactory(char what): Creates a Stack for 's' and a Queue for 'q'.
4. Changed object creation in main(): Instead of directly creating objects, we use the factory function.
5. Added virtual ~DataStruct(): Ensures proper destruction through the base-class pointer.
6. Updated tail in retrieve functions: Sets it to NULL when the last node is removed.

The most important concept demonstrated here is that a base-class pointer (DataStruct *p) can point to either a Stack or Queue object, 
and virtual functions ensure that the correct implementation of store() and retrieve() is called.



/*  Yes! `DataStructFactory()`**&#x20;is conceptually very similar to&#x20;**`generator()`**&#x20;in your second program "Shape".** 
Both are factory functions that create objects of derived classes and return pointers to them using an abstract base-class pointer.

### **Comparison**

| `generator()`                                 | `DataStructFactory()`         |
| --------------------------------------------- | ----------------------------- |
| Returns `Shape *`                             | Returns `DataStruct *`        |
| Creates `Line`, `Rectangle`, `Triangle`, etc. | Creates `Stack` or `Queue`    |
| Uses `rand()` to select a class               | Uses `what` to select a class |
| Returns a base-class pointer                  | Returns a base-class pointer  |

### **The main similarity**

Your second program:

```
Shape * generator() {
    switch(rand()%4) {
        case 0: return new Line;
        case 1: return new Rectangle;
        case 2: return new Triangle;
        case 3: return new NullShape;
    }
    return NULL;
}
```

Our new program:

```
DataStruct * DataStructFactory(char what) {

    if(what == 's')
        return new Stack;

    else if(what == 'q')
        return new Queue;

    else
        return NULL;
}
```

### **How they work**

1. The factory function receives information about which object to create.
2. It creates an object of the appropriate derived class using `new`.
3. It returns the object's address through a base-class pointer.
4. The calling program uses that pointer to access the derived class's overridden virtual functions.

**The main difference:** `generator()` selects an object randomly, whereas `DataStructFactory()` selects an object according to the character supplied by the user/program.

Both demonstrate **factory functions and runtime polymorphism in C++**.



*/
