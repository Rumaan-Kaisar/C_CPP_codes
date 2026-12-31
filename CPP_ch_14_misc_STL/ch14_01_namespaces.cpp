				
/*  ------------------------    chapter    ------------------------

14.1 namespace Details
Namespaces purpose is to localize the names of identifiers to avoid name collisions. Prior to the invention of namespaces, all of variable, function, and class names competed for slots in the global namespace, and many conflicts arose. For example,
If your program defined a function called toupper(), it could (depending upon its parameter list) override the standard library function toupper() because both names would be stored in the global namespace. 
Name collisions were compounded when two or more third-party libraries were used by the same program. In this case, it was possible-even likely-that a name defined by one library would conflict with the same name defined by another library.
In early the entire C++ library was defined within the global namespace (which was, of course, the only namespace). Now, however, the C++ library is defined within its own namespace std, which reduces the chance of name collisions. 
The namespace localizes the visibility of names declared within it, a namespace allows the same name to be used in different contexts without giving rise to conflicts.  You can also create your own namespaces within your program to localize the visibility of any names that you think might cause conflicts. This is especially important if you are creating class or function libraries.
The namespace keyword allows you to partition the global namespace by creating a declarative region. In essence, a namespace defines a scope. The general form of namespace :
namespace name {  /* declarations */  }
Anything defined within a namespace statement is within the scope of that namespace.
Here is an example of a namespace:
namespace MyNameSpace {
int i, k;
void myfunc(int j){ cout << j; }
class myclass{ public :
void seti(int x){ i = x; }
int geti(){ return i; }	
  };
   }
i, k, mufunc(), and the class myclass are part of the scope defined by the MyNameSpace namespace.
Scope resolution operator to access class/members inside namespace: Since namespace defines a scope, you need to use the scope resolution operator to refer to objects declared within a namespace from outside that namespace. 
Declaring object: To declare an object of type myclass from outside MyNameSpace,
MyNameSpace :: myclass ob;
To access a member of a namespace from outside its namespace, precede the member's name with the name of the namespace followed by the scope resolution operator.
Accesing members: To assign the value 10 to i from code outside MyNameSpace, 
MyNameSpace :: i = 10;
Identifiers declared within a namespace can be referred to directly within that namespace. For example, in MyNameSpace the "return I" statement uses i directly. 
The keyword "using": Sometime it’s a pain to use "::" for too many references. In that case we use the "using" keyword.  The using statement has these two general forms:
using namespace name ;	using name :: member ;
In this form, name specifies the name of the namespace you want to access. When you use this form, all of the members defined within the specified namespace are brought into the current namespace and can be used without qualification. 	In the second form, only a specific member of the namespace is made visible. 

For example, assuming MyNameSpace as shown above, the following using statements and assignments are valid:
using namespace MyNameSpace ;  /* all members are visible */ 
i = 10; 	                /* all members of MyNameSpace are visible */ 	Using namespace MyNameSpace :: k; /*only k is made visible */ 
k = 10; 			/* OK because k is visible */ 
There can be more than one namespace declaration of the same name. This allows a namespace to be split over several .cpp files or even separated within the same .cpp file. Consider the following example:
namespace NS { int i; }
// ... . . . .. .. .
namespace NS { int j; }
Here NS is split into two pieces. However, the contents of each piece are still within the same namespace, NS.
A namespace must be declared outside of all other scopes, with one exception: a namespace can be nested within another. For example, you cannot declare namespaces that are localized to a function.
There is a special type of namespace, called an unnamed namespace, that allows you to create identifiers that are unique within a file. It has this general form:
namespace { /* declarations */  }
i.e, within the .cpp file that contains the unnamed namespace, the members of that namespace can be used directly, without qualification. But outside the file, the identifiers are unknown.

Note
You will not usually need to create namespaces for most small-to medium-sized programs. namespaces are useful for creating libraries of reusable code or if you want to ensure the widest Portability.

Example 1: Here is an example that illustrates the attributes of a namespace.
using namespace std;

/* define a namespace */ 
namespace firstNS { 
class demo { int i;
public :
demo(int x){i = x;}
void seti(int x){i = x;}
int geti(){return i;}	};

char str[] = " Illustrating namespaces \n";
int counter ;
}

/* define another namespace */ 
namespace secondNS { int x, y; }

int main(){
firstNS :: demo ob(10) ;           /* Creating object, use scope resolution */ 
cout << " Value of ob is: " << ob.geti();       /* direct uses of object 'ob' */
cout << endl ;
ob.seti(99) ;
cout << " Value of ob is now : " << ob.geti();
cout << endl ;

using firstNS :: str; 	/* bring str into current scope */ 
cout << str ;	/* work with both namespaes */

	/* bring all of firstNS into current scope */ 
using namespace firstNS ;
for ( counter = 10; counter ; counter --) cout << counter << " ";
cout << endl ;

	/* use secondNS namespace */ 
secondNS ::x = 10; 		/* accessing and setting values */
secondNS ::y = 20; 	/* accessing and setting values */
cout << "x y: " << secondNS ::x;
cout << ", " << secondNS ::y << endl ;

	/* bring another namespace into view */ 
using namespace secondNS ;
demo xob(x), yob(y); 	/* using secondNS with firstNS */
cout << "xob , yob : " << xob.geti() << ", ";
cout << yob.geti() << endl ;
return 0; }
 	
Output : 	Value of ob is : 10
		Value of ob is now : 99
		Illustrating namespaces
		10 9 8 7 6 5 4 3 2 1
		x, y: 10, 20
		xob, yob: 10, 20
Notice, once object "ob" has been declared, its member functions can be used without namespace qualification.
The program illustrates one important point: using one namespace does not override another. When you bring a namespace into view, it simply adds its names to whatever other namespaces are currently in effect. Thus, by the end of this program the std [C++'s standard library, 1st line], firstNS, and secondNS namespaces have been added to the global namespace.

Example 2: Namespace can be split between .cpp files or within a single .cpp file; its contents are additive. 
namespace Demo{ int a; } 		/*  a is In Demo namespace */ 
int x; 				/* x is in global namespace */ 
namespace Demo{ int b; } 		/* b is in Demo namespace , too */  
int main(){ 	using namespace Demo ;
a=b=x=100; cout << a << " " << b << " " << x;  return 0; }
Here the Demo namespace contains both a and b, but not x.
Example 3 (Explicit std :: qualification): Standard C++ defines its entire library in its own namespace, std. This is the reason that in our all previous programs we've used : 	using namespace std;
This causes the std namespace to be brought into the current namespace, which gives you direct access to the names of the functions and classes defined within the library without having to qualify each one with  std :: .
We can explicitly qualify each name with std:: . For example, following does not bring the standard library into the global namespace.
#include <iostream>
int main(){ 	double val;
std :: cout << " Enter a number : "; 
std :: cin >> val ;
std :: cout << " This is your number : "<< val;
return 0; }
Here cout and cin are both explicitly qualified by their namespace. That is, to write a standard output you must specify std::cout, and to read from standard input you must use std::cin.
However if you are using only a few names form the standard library, you can still use those names without an std:: qualification but you will not be bringing the entire standard library into the global namespace. You have to declare the function names after       #include <iostream>    using the form:	 using std :: function_names;

#include <iostream>

/* gain access to cout and cin */
using std :: cout;
using std :: cin;	int main(){ 	double val;
		cout << " Enter a number : "; 
		cin >> val ;
		cout << " This is your number: "<< val;
	return 0; }
Here cin and cout can be used directly, but the rest of the std namespace has not been brought into view.

Example 4(Replace static with namespace): In C, if you want to restrict the scope of a global name to the file in which it is declared, you declare that name as static.  In C++ the use of static global declarations is still allowed, but a better way to accomplish the same result is to use an unnamed namespace.
In C : Consider the following two files that are part of the same program:	In C++ :  A better way to accomplish the same end is to use an unnamed namespace
File One	File Two	File One	File Two
static int counter ;
void f1(){
             counter = 99;       /* OK */ 
	}	extern int counter ;
void f2(){
	counter=10; /*error */ 
	}
	/* unnamed namespace */
namespace { int counter ; }

void f1(){
             counter = 99;       /* OK */ 
	}	extern int counter ;
void f2(){
	counter=10; /*error */ 
	}

Since counter is defined in File One, it can be used in File One. In File Two, even though counter is specified as extern, it is still unavailable, & any attempt to use it results in an error. 
By preceding counter with static in File One, the programmer has restricted its scope to that file.	Here counter is also restricted to File One. 
The use of the unnamed namespace rather than static is the method recommended by Standard C++.



*/  
