
2. The following program demonstrates const cast.
// Demonstrate const_cast
# include <iostream >
using namespace std ;
void f( const int *p)
{
int *v;
// cast away const - ness
v = const_cast < int *> (p);
*v = 100; // now , modify object through v
}
int main ()
{
int x = 99;
cout << "x before call : " << x << endl ;
f(&x);
cout << "x after call : " << x << endl ;
return 0;
}
The output produced by this program is shown here.
x before call: 99
x after call: 100
As you can see, x was modified by f() even though the parameter to f() was specified as
a const pointer.
It must be stressed that the use of const cast to cast way const-ness is a potentially
dangerous feature. Use it with care.

