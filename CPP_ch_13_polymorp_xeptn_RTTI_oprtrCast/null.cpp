


// ----  rev[04-Nov-2026]  ----

// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-


// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// -=-=-=-=-=-=-=-    Review Skills Check    -=-=-=-=-=-=-=-





// -=-=-=-=-=-=-    Mastery Skills Check    -=-=-=-=-=-=-







// -=-=-=-=-=-=-=-=-    Cumulative Skills Check    -=-=-=-=-=-=-=-=-


// ----  rev[18-Dec-2026]  ----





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


/*  Example 3: Create a class hierarchy that has at its top an abstract class called DataStruct. 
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
    i = head->num;  // get value
    p = head;       // old front
    head = head->n  // move front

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


### **How they work**

1. The factory function receives information about which object to create.
2. It creates an object of the appropriate derived class using new.
3. It returns the object's address through a base-class pointer.
4. The calling program uses that pointer to access the derived class's overridden virtual functions.

**





*/
