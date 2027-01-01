
/*  ------------------------    chapter    ------------------------
Final look at constructors:

14.5 Initializing object using "=" and the "explicit" specifier
Consider the following program:
class myclass{ 	int a;
		public:
			myclass(int x){a=x;}      /* constructor */
			int geta(){return a;}  };	int main(){	myclass ob(4) ;
		cout << ob.geta();
	return 0;}
Here the constructor for myclass takes one parameter. Notice, how ob is declared in main(). The value 4, specified in the parentheses following ob, is the argument that is passed to myclass()'s parameter x, which is used to initialize a. 
However, there is an alternative way to initialize objects. For example, the following statement also initializes a to 4:
myclass ob = 4;    /* automatically converts into myclass(4) */
This form of initialization is automatically converted into a call to the myclass constructor with 4 as the argument. That is, the preceding statement is handled by the compiler as if it were written like this:   myclass ob(4);
In general, any time that you have a constructor that requires only one argument, you can use either ob(x) or ob = x to initialize an object. The reason for this is that whenever you create a constructor that takes one argument, you are also implicitly creating a conversion from the type of that argument to the type of the class.
The "explicit" specifier: If you do not want implicit conversions to be made, you can prevent them by using explicit. The explicit specifier applies only to constructors. A constructor specified as explicit will be used only when an initialization uses the normal constructor syntax (i.e.  ob(x) ). It will not perform any automatic conversion.  Here is myclass() declared as explicit:
explicit myclass(int x){ a = x; }
Now only constructors of the form myclass ob(110);  will be allowed.
Example 1: There can be more than one converting constructor in a class. For example, consider this variation on myclass:
class myclass { 	/*. . . . */
	public :	myclass (int x) { a = x; }
		myclass ( char *str ) { a = atoi (str ); }
	/*. . . . */};	int main() {myclass ob1 = 4; 	            /* converts to myclass(4) */ 
	      myclass ob2 = "123 "; 	            /* converts to myclass("123") */ 
	/*. . . . */;}
Since both constructors use different type arguments (as, of course, they must), each initialization statement is automatically converted into its equivalent constructor call.
Example 2(update via "=" ): The automatic conversion from the type of a constructor's first argument into a call to the constructor itself has interesting implications. Consider myclass from Example 1, the following main() function makes use of the conversions from   int   and   char *    to assign ob1 and ob2 new values.
int main(){	myclass ob1 = 4; 			/* converts to myclass(4) */ 
		myclass ob2 = "123 "; 		/* converts to myclass ("123") */ 

/* use automatic conversions to assign new values */ 
ob1 = "1776"; 			/* converts into ob1 = myclass ("1776"); */ 
ob1 = 2001; 				/* converts into ob1 = myclass (2001); */ 
    }
Example 3: To prevent the conversions just shown, you could specify the constructors as explicit, as shown here:
#include <iostream >
#include <cstdlib >  	/* use it for atoi() */
using namespace std;
class myclass {	int a;
    public:  	explicit myclass(int x){ a = x; } 		/* prevent auto conversion */
explicit myclass(char *str){ a = atoi(str); } 	/* prevent auto conversion */
int geta(){ return a; }
};


*/  
