Reviewing a Custom printf Implementation: A Critical Evaluation of AI-Assisted Code Review

1. Introduction
The printf project is a low-level C programming exercise that involves recreating some of the functionality of the standard C library printf function.
It requires an understanding of format strings, variadic functions, pointers, and output handling.
This article examines my custom printf implementation and evaluates how effectively AI can review low-level C code. The goal is not simply to accept AI-generated feedback, but to examine its technical accuracy and determine which findings are supported by the actual implementation.
2. Focus Area: Variadic Argument Handling (va_list)
My selected focus area is Variadic Argument Handling (va_list).
This is an essential part of printf because the function accepts a variable number of arguments and retrieves them according to the format specifiers.
The main macros involved are:
va_list : Declares a variable used to access the argument list.
va_start : Initializes access to the variable arguments.
va_arg : Retrieves the next argument with a specified type.
va_end : Ends the use of the argument list.

Correct argument ordering, type matching, and argument-list handling are important because incorrect usage can lead to undefined behavior.
3. AI Prompt
I used the following prompt to request a technical review of my implementation:
I am working on a custom implementation of the C printf function.
Review the complete codebase I provide, focusing specifically on Variadic Argument Handling (va_list).
Please:
Explain how variadic arguments are initialized, accessed, and cleaned up in this implementation.
Evaluate whether va_list, va_start, va_arg, and va_end are used correctly.
Identify potential portability issues, undefined behavior, or edge cases related to variadic argument handling.
Explain how the argument list is passed between functions and whether this design is reliable.
Support each finding with references to the relevant code.

Do not rewrite, optimize, or fix the code. I need a technical review so I can critically evaluate your feedback myself.
If you are uncertain about any issue, explicitly state that uncertainty.
4. Summary of AI Feedback
The AI review identified several points related to variadic argument handling.
First, it confirmed that va_list is declared in _printf, and va_start(args_format) is used to initialize access to the variable arguments.
It also identified that va_arg is used in handle_format to retrieve arguments according to their format specifiers:
%c retrieves an int.
%s retrieves a char *.
%d and %i retrieve an int.

The review confirmed that retrieving %c as an int is correct because character arguments undergo integer promotion when passed to a variadic function.
However, it raised an important concern about passing va_list to another function.
In this implementation, _printf passes args to handle_format, which then accesses the argument list using va_arg. The AI identified that this design raises a portability and correctness concern because the C standard specifies restrictions on using a va_list after it has been passed to another function that consumes it.
The review also discussed other implementation details, including NULL string handling, unsupported format specifiers, and incomplete format strings.
5. Critical Evaluation
I evaluated the AI feedback against the actual source code and the rules of the C language rather than accepting every statement automatically.
5.1 Correct Feedback: Initialization and Cleanup
The AI correctly identified the use of va_start and va_end.
In _printf.c, the argument list is initialized using:
va_start(args, format);
After processing the format string, the implementation calls:
va_end(args);
These operations are necessary when working with variadic arguments.
5.2 Correct Feedback: Argument Type Matching
The AI correctly explained the argument types used by the implementation.
For example:
c = va_arg(args, int);
Using int for %c is correct because of the default argument promotions in C.
Similarly, retrieving %s as char * and %d and %i as int matches the expected argument types for these supported specifiers.
This feedback was technically accurate and helped clarify why the type used with va_arg matters.
### 5.3 Important Finding: Passing va_list Between Functions

The most important finding concerned the way the argument list is passed between `_printf` and `handle_format`.

In `_printf.c`, the argument list is passed to the helper function:

```c
count += handle_format(format[i], args);
```

The helper function is declared as:

```c
int handle_format(char format, va_list args);
```

Inside `handle_format`, `va_arg` is used to retrieve the next argument.

According to the C standard, when a `va_list` is passed to another function and that function uses `va_arg` on it, the value of the original `va_list` in the calling function becomes indeterminate. It must not be referenced again before being passed to `va_end`.

In this implementation, `_printf` continues processing the format string and passes `args` to `handle_format` again when it encounters another format specifier.

Therefore, repeatedly using the original argument list in this way raises a portability and standards-compliance concern.

I consider this a valid and important finding because it is supported by the C standard, not merely a stylistic preference. The exact behavior can depend on the implementation of `va_list`, but this does not remove the underlying standards issue.
### 5.4 Other Potential Issues

The AI also identified some additional implementation details and edge cases:

- **NULL string pointer:** The implementation handles a NULL string pointer by printing `(null)` in `print_string`.
- **Unsupported format specifier:** An unsupported format specifier is handled by printing `%` followed by the unknown character.
- **Trailing percent sign:** The initial implementation silently ignored a format string ending with `%`. This was later addressed by adding explicit handling for a trailing percent sign.
- **Write error handling:** The initial implementation did not check the return values of `write()`. This was improved by checking write operations and returning `-1` when an output error occurs.

These observations helped identify areas for improvement. However, they are separate from the main focus of this review, which is variadic argument handling.

I also recognize that identifying a potential issue does not automatically prove that it occurs in every execution environment. Testing and further investigation are necessary before making claims about actual runtime behavior.
6. Reflection on AI as a Code Reviewer
This review showed me that AI can be useful for identifying technical concerns and explaining unfamiliar C language concepts.
One particularly useful part was the explanation of how va_list is passed between functions and why its behavior requires careful attention.
However, AI feedback should not be accepted without verification. A review may contain general observations that do not necessarily represent actual defects, or it may fail to explain the technical rules behind a finding.
I also learned that understanding the C standard is important when evaluating low-level code. For example, knowing that va_arg retrieves arguments is not enough; it is also necessary to understand the restrictions on passing and reusing a va_list.
Overall, I consider AI a useful starting point for code review, but the developer remains responsible for verifying its findings through technical knowledge, source-code inspection, and testing.
7. Core Learning Objectives
7.1. Program Flow
The _printf function is the main entry point of the program. It receives a format string and a variable number of arguments.
The program processes the format string character by character:
If the current character is not %, it prints the character directly.
If it encounters %, it calls handle_percent to process the format specifier.
handle_percent passes the specifier to handle_format.
handle_format determines the required operation and calls the appropriate printing function, such as print_string or print_number.

For example, when processing _printf("Name: %s, Age: %d\n", "Sara", 24), the program prints the regular text and delegates %s and %d to their corresponding handlers.
7.2. Format Parsing
Format parsing is the process of examining the format string and identifying format specifiers.
In this implementation, _printf uses a loop to read the format string until it reaches the null terminator (\0). When it encounters %, the next character determines how the corresponding argument should be handled.
The implementation supports %c, %s, %d, %i, and %%.
7.3. Dispatcher
A dispatcher determines which operation should be performed based on the format specifier.
In this project, handle_format acts as a dispatcher using conditional statements (if). It checks the specifier and selects the appropriate function.
For example:
%s calls print_string.
%d and %i call print_number.
%c prints a character directly.
%% prints a literal percent sign.

This approach keeps format handling organized and separates the responsibilities of the different functions.
7.4. Function Pointers
Function pointers can be used as an alternative approach to dispatching operations. Instead of using multiple conditional statements, a function pointer table can map each format specifier to its corresponding handler.
However, this implementation uses conditional dispatching in handle_format rather than function pointers. This was the approach chosen for the current implementation, while function pointers remain an alternative design that could be considered in a future improvement.
8. Conclusion
AI-assisted code review can be valuable when working with low-level C programming, especially when examining complex topics such as variadic arguments and undefined behavior.
In this review, AI helped identify a significant concern in the way the implementation passes and reuses va_list across functions. More importantly, evaluating this finding against the C standard demonstrated why critical analysis is necessary.
The main lesson I learned is that AI should support the developer's understanding and judgment rather than replace them. Reliable code reviews require technical evidence, independent verification, and a clear understanding of the programming language.
Individual Contribution
I completed the printf implementation individually after my teammate withdrew from the bootcamp. Therefore, the implementation and this technical review represent my individual work.
