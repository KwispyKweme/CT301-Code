If you don't want to bother to read all of the code here to try and figure out what is going on, i can explain it here.

Calculator.cpp - This is the main of my calculator program, it includes the Element, Operation and Parser Classes, along with other libraries to make it function properly. 
                When giving arguments in the command line, starting after ./calculator which is argument[0], a flag is then provided. 
                -c puts the program into general calculator/terminal mode. This is used for basic equations and as such, only takes exactly 3 arguments after the flag is set.
                -f puts the program into filemode, which only allows one argument past that, which has to be the name of a file you want it to read.
                The FileMode function first checks to see whether the file can be opened, otherwise it will parse through the file until it either finds an error or the file can't be read anymore. 
                The Do_Math function inside of calculator exists as it is now, takes in an equation as a string, builds the expression, evaluates it and prints the result. Should that fail along the way, catch blocks are used to catch any of the errors expected to see in the program.

exceptions.h
              -This file is simple, it simply declares custom exceptions for the calculators classes. The messages they are assigned with are given throughout the program when they are called.
              -There are currently 5 custom exceptions
              -Note, there is currently no custom exception for trig functions, as it is not fully implemented

Parser.cpp
            -This class is doing a bulk of the work. This parser takes a space separated equation string [ex. ( 15 + 17 ) + 8 ], and converts it into a dynamically allocated expression tree of Element objects using the two-stack algortihm.
            To start with the ReduceTop function, this is a helper function which takes the top operator of the operators stack and the top two operands of the operands stack, creates an Operation object, deletes the popped operands, then pushes the new Operation onto the operand stack. It should be noted that the operator is not deleted as it is just a raw value not a pointer like the operands are. Additonally, operators.pop here doesn't pop parentheses, this is handled elsewhere. 
            - The Precedence function is a function which assigns operators different precedence values.
            - The Parse function is where the magic happen. It starts by building two stacks, one for operands and one for operators. Similar to older versions of this project, this splits the provided string into tokens. It will then push things onto stacks as it goes along the equation string. Once it encounters a right parentheses, provided operator stack isn't empty and the top isn't a left parentheses, the parser will call ReduceTop to create an Operation object. If there are no parentheses, the parser will run until there are no token left to read, then apply precedence rules to create Operations.
            - It should be noted that currently trig functions are not supported. while the Parse can indeed read the tokens, it does not create objects or evaluate properly at this time, as such, using trig functions may cause fatal errors. 


Element.cpp
            - This class serves to handle Element objects, which are usually the operands within an Operation object.
            

Operation.cpp -This class inherits from Element, overriding most of its functions in order to create an operation Object using element objects and operator. 

Trig_functins.cpp - This class also inherits from Element and uses it's own versions of its functions. This serves to provide functionality to create Trig_function objects, provided the functions are sine, cosine or tangent. Currently, calling something like sin( 50 ), throws a fatal error as it hasn't been fully implemented into parser or Do_math. 

IMPORTANT -- DO NOT ATTEMPT TO USE TRIG FUNCTIONS!. THEY DO NOT WORK CORRECTLY AT THIS TIME. I WILL FIX THIS FUNCTIONALITY LATER THIS WEEK.



Additional Notes: 
- Because of the way I am handling printing, an extra pair of parentheses will be added to equations when they are printed out. This is expected behavior and doesn't affect calculations. 
- Filemode_test.txt is my test file for filemode and for the functionality of the classes in that mode. Feel free to use it for your own testing, or make your own.
