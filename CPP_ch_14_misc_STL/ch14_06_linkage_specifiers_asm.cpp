
/*  ------------------------    chapter    ------------------------

14.6 LINKAGE specifier for linking other language. asm  for linking assembly language.
Linkage specifier tells the compiler that one or more functions in your C++ program will be linked with another language that might have a different approach to naming, parameter passing, stack restoration, and the like. 
All C++ compilers allow functions to be linked as either C or C++ functions. Some also allow to link functions with Pascal, Ada, Or FORTRAN.
To cause a function to be linked for a different language, use this general form of the linkage specification:
extern "language" function_prototype ;
Here language is the name of the language with which you want the specified function to link. 
If you want to specify linkage for more than one function, use this form of the linkage specifcation:
extern "language" { function_prototypes }
All linkage specification must be global; they cannot be used inside a function.
The most common use of linkage specifications occur when linking C++ programs to C code.
For example following links func() as a C, rather than a C++, function which can be compiled by a C compiler:
extern "C" int func(int x); 	/* link as C function */
The fragment tells the compiler that f1(), f2(), and f3() should be linked as C functions:
	
     extern "C" { void f1();
     int f2(int x);
     double f3(double x, int *p); }
asm: To link assembly language routines with a C++ program use the special keyword asm, which allows you to embed assembly language instructions  within a C++ function. These instructions are then compiled as is. 
The advantage of using an in-line assembler is that your entire program is completely defined as a C++ program and there is no need to link separate assembly language files. The general form of the asm keyword is shown here:
asm("op_code");
where op_code is the assembly language instruction that will be embedded in your program.
This fragment embeds several assembly language instructions into func():	
/* Don 't try this function! */
void func(){ 	asm("mov bp , sp");
asm(" push ax");
asm("mov c1 , 4");
// ...}
Note: 
several compilers accept these three slightly different forms of the asm statement:
asm op_code;	asm op_code newline	asm { instruction sequence }
Here op-code is not enclosed in double quotes. Because embedded assembly language instruction tends to be implementation dependent, you will want to read your compiler's user manual on this issue.
Microsoft Visual C++ uses _ _asm for embedding assembly code. It is otherwise similar to asm.
You must be an accomplished assembly language programmer in order to successfully use in-line assembly language.


*/  
