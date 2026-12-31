				
/*  ------------------------    chapter    ------------------------

14.3 static Class Members
class member variables can be declared as static. By using static member variables, you can bypass a number of rather tricky problems. 
When you declare a member variable as static, you cause only one copy of that variable to exist-no matter how many objects of that class are created. Each object simply shares that one variable. 
Also, the same static variable will be used by any classes derived from the class that contains the static member.
Remember, for a normal member variable, each time an object is created, a new copy of that variable is created, and that copy is accessible only by that object.  While static variable is shared by all objects.

A static member variable exists before any object of its class is created. In fact, it is actually possible to access a static member variable independent of any object.
In essence, a static class member is a global variable that simply has its scope restricted to the class in which it is declared. 
When you declare a static data member within a class, you must provide a definition for it elsewhere, outside the class. To do this, you re-declare the static variable, using the scope resolution operator to identify which class it belongs to.
Static member function: A member function can be declared as static, but it is not common. A static member function can access only other static members of its class. Also it can access non-static global data and functions.
A static member function can be invoked by an object of its class, or it can be called independent of any object, via the class name and the scope resolution operator.
A static member function does not have a this pointer. 	Virtual static member functions are not allowed.	Static member functions cannot be declared as const or volatile. 

Note
All static member variables are initialized to 0 by default. However, you can give a static class variable an initial value of your choosing.
Static member variables helps to avoid the need for global variables. Because classes that rely upon global variables almost always violate the encapsulation principle that is so fundamental to OOP and C++.
Example 1: Following uses a static member variable:
class myclass{ 	static int i; 		     /* static private variable*/
	public : 	void seti(int n){ i = n; }
		int geti(){ return i; }
	          };

int myclass :: i; 	       /* Definition of myclass :i. i is still private to myclass .*/ 	int main(){ myclass o1, o2;
	      o1.seti(10) ;
cout << "o1.i: " << o1.geti() << '\n';            /* displays 10 */ 
cout << "o2.i: " << o2.geti() << '\n';    /* also displays 10 */ 
return 0; }
Only object o1 actually sets the value of static member i. However, since i is shared by both o1 and o2  both calls to geti() display the same result.
Notice, i is declared within myclass but defined outside of the class. Separate definition ensures that storage for i is defined. 
Technically, a class declaration is only a declaration, no memory is actually set aside for that declaration. Since a static data member implies that memory is allocated for that member, a separate definition is required that causes storage to be allocated.
Example 2: static member can be accessed within a program independent of any object. The following modified preceding program sets the value of i to 100 without any reference to a specific object. 
class myclass{ public : static int i;         /* static changed topublic variable*/
		          void seti(int n){ i = n; }
		          int geti(){ return i; }
	          };

int myclass :: i; 	       /* Definition of myclass :i. i is still private to myclass .*/ 	int main(){ myclass o1, o2;
	      myclass::i = 100 	     /* set i directly */ 
cout << "o1.i: " << o1.geti() << '\n';            /* displays 10 */ 
cout << "o2.i: " << o2.geti() << '\n';    /* also displays 10 */ 
return 0; }
Notice in " myclass ::i = 100; "  the use of the scope resolution operator and class name to access i. Here no object is referenced, i is set directly.
Example 3: static member functions have limited applications, but one good use for them is to "pre-initialize" private static data before any object is actually created. Consider following,

class static_func_demo{  static int i; 			     /* static member variable */
		   public:  static void init(int x){i = x;}  /* static member function. It initializing i .*/
	     void show(){ cout << i; }
			  };

int static_func_demo ::i; 					     /* define i  */ 

int main(){static_func_demo :: init(100) ; 		 /* initializing static data before object creation */ 
	    static_func_demo x; 				     /* creating object x */
 x.show(); 					     /* displays 100 */ 
return 0;}
Here i is initialized by the call to init() before an object of static_func_demo exists.



*/  
