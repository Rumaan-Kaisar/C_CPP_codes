				
/*  ------------------------    chapter    ------------------------

14.2 Conversion function (CvF)
To convert an object of one type into an object of another we can use an overloaded operator function.  However an easier (and better) way is : using a conversion function. It allows an object to be included directly in an expression involving the target type.
A conversion function converts an object into a value compatible with another type, which is often one of the built-in C++ types. In essence, a conversion function automatically converts an object into a value that is compatible with the type of the expression in which the object is used. The general form of a conversion function:

operator type(){ return value ; }
Here type is the target type you will be converting to 
value is the value of the object after the conversion has been performed. 
Conversion functions return a value of type type. 	No parameters can be specified, and 
A conversion function must be a member of the class for which it performs the conversion.

Example 1: In the following program, the coord class contains a conversion function that converts an object to an integer. In this case, the function returns the produce of the two coordinates;

class coord { int x, y;
	public :
	       coord (int i, int j) { x = i; y = j; }
	       operator int() { return x*y; }          /* conversion function */ 
	};	int main(){     coord o1(2, 3), o2(4, 3);
	         int i;
	         i = o1;        /* automatically convert to integer */ 
	         cout << i << '\n';
	         i = 100 + o2; 	              /* convert o2 to integer */ 
	         cout << i << '\n';
	return 0;}
Notice that the conversion function operator int() { return x*y; }   is called when o1 is assigned to an integer and when o2 is used as part of a larger integer expression. 
By using a conversion function, you allow classes that you create to be integrated into "normal" C++ expressions without having to create a series of complex overloaded operator functions.
Example 2: Following converts a string of type strtype into a character pointer to str.
#include <iostream >
#include <cstring >
using namespace std;
class strtype { char str[80];
	            int len ;
	public :
	           strtype ( char *s) { strcpy (str , s);   len = strlen (s);  }
	           operator char *() { return str; }            /* CvF : convert to char * */ 
	         };	int main() { strtype   s(" This is a test ");
	      char *p, s2[80];
	      p = s; 		/* convert to char *  */ 
	      cout << " Here is string : " << p << '\n';
/* convert to char * in function call */
	      strcpy (s2, s);
	      cout << " Here is copy of string : " 
	                << s2 << '\n';
	return 0; }
As you can see, not only is the conversion function invoked when object s is assigned to p (which is of type char *), but it is also called when s is used as a parameter to strcpy().
Conversion function also helps you to integrate your classes into C++'s standard library functions. We know strcpy() has the prototype: 
char *strcpy( char *s1, const char *s2);
Because the prototype specifies that s2 is of type char * , the conversion function to char *  is automatically called. 


*/  
