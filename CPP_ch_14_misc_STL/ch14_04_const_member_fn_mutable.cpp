				
/*  ------------------------    chapter    ------------------------

14.4 const MEMBER FUNCTIONS AND mutable
Class member functions can be declared as const. When this is done, that function cannot modify the object that invokes it (Also, a const object cannot invoke a non-const member function). 
A const member function can be called by either const or non-const objects.
const: To specify a member function as const, use the keyword "const" after/following the function's parameter declaration. Eg:
class X{ int some_var ;
   public : 
  int f1() const ; 		/* const member function */ 
};
mutable: To overrides the const-ness of a const function, use mutable. It gives ability to a const function to modify one or more selected members of a class (among the other members which we don’t want to modify). 
That is, a mutable member can be modified by a const member function.
Example 1: The purpose of declaring a member function as const is to prevent it from modifying the object that invokes it. 
class Demo {	int i;
	public : 	int geti() const { return i; }           /* ok */ 
		void seti(int x) const { i = x; }     /* error! i can't be set from a const function */ 
	     };	int main() { Demo ob;
	      ob.seti(1900) ;
	      cout << ob.geti();
	return 0; }
This program will not compile because seti() is declared as const. This means that it is not allowed to modify the invoking object. Since it attempts to change i, the program is in error. 
Since geti() does not attempt to modify i, it is perfectly acceptable.
Example 2: To allow selected members to be modified by a const member function, specify them as mutable. 
class Demo {  mutable int i;
	        int j;
	public :
	        int geti() const { return i; }	 /* ok */
	        void seti(int x) const {i = x;}         /* now, OK. Since i is mutable and can be modified 
						       from const function */ 

//	following Still Wrong ! since j isn't mutable and const function can't modify it
//	void setj(int x) const { j = x; }   
	   };	
int main() { Demo ob;
	      ob.seti(1900) ;
	      cout << ob.geti();
	return 0; }
Here i is specified as mutable, so it can be changed by the seti() function. 
However, j is not mutable, so setj() is unable to modify its value.



*/  
