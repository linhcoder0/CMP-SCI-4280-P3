Objective

Using proper architectural standards and modularization, and assuming P1 provides the function scanner() returning one token at a time from the input source being processed, build a parser to the specified BNF and build the parse tree.

If using generative AI, you must "own" the code, and anyone can be asked for a demonstration with explanations to get any credit. You may generate code for some aspects, but unlikely all at once, so you would have to put the solutions together to create a final solution.

Future projects will use the same or similar requirements invocation. If you code this properly and with good modularity, you will be able to reuse it easily. 
Extension

We use the same input file extension as in P0 and P1.
Submission 

/accounts/classes/janikowc/submitProject/submit_cs4280s2_P2 SubmitFileOrDirectory

If you received an email before the due date asking you to demo your project in person, you must do so within 10 days of the due date by visiting stated office hours or arranging a separate meeting during the 10-day window. Failure will result in 0.
Invocation

> P2 [file]

with the invocation as before with projects P0 and P1. Wrong invocations will not be graded.
Functional specifications

The project BNF grammar should be LL(1) with possible modifications. The grammar should only use tokens from P1. Let me know if you suspect problems.

You need to compute First() sets as needed (for any nonterminal that has multiple productions). If a token doesn't match any of the sets in the function for the nonterminal, issue a detailed error; however, if there is the empty production, then instead of the error, you use the empty production - return from the function.

Use your P1 scanner module but keep it separate. You no longer need to call testScanner() - remove the call.

Implement the parser in a separate file (parser.c and parser.h) including the initial auxiliary parser() function and all nonterminal functions. Call the parser function from the main function after all the checks on the main arguments and anything needed to initiate your scanner. This call basically replaces your testScanner() call in P1.  The auxiliary parser() function  returns the parse tree to the main function upon success, or generates an error.  

Implement testTree(), called from main after the call to parser() to generate the tree. testTree() should be implemented in a separate file or with the parser functions. testParser() will just display the tree in preorder traversal, as we did in P0. Each node prints on a separate line, with indentations as in P0, the node's label followed by all stored tokens, followed by calling its children left to right.

By observing the printout we will determine if the tree was produced correctly. Remember that your tree may be complete or can be abstract with some tokens not stored into the tree. In general, all identifier tokens, all number tokens, and all operator/delimiter tokens must be in the tree.

The project P2 and subsequent projects will be tested assuming white spaces separate all tokens and testing with file input.
Grading

Points 100
10% structure/standards
90% performance 
  properly displaying syntax errors 40%
  proper tree as demonstrated by the testing display 50%