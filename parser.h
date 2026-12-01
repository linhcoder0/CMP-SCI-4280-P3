#ifndef PARSER_H
#define PARSER_H
#include "node.h"
#include <iostream>
using namespace std;

// <program>  ->     <vars> <block> 
// <vars>         ->     empty | identifier % integer <vars>
// <block>       ->     go <vars> <stats> og
// <stats>        ->     <stat> | <stat> ;  <stats> 
// <stat>          ->     <in>   | <out>   | <block> | <cond>  | <iter>  | <assign>
// <in>             ->     in identifier 
// <out>           ->     out <exp> 
// <cond>        ->     if ( <exp> <rel> <exp>) <stat> fi
// <iter>           ->     loop <stat> ( <exp> <rel> <exp> ) pool
// <assign>      ->     var identifier = <exp>
// <rel>            ->      .le | .lt | .ge | .gt | == | !=                              
// <exp>          ->      <M> * <exp> | <M> 
// <M>             ->      <N> + <M> | <N> - <M> | <N>      
// <N>             ->      - <N> |  <R>
// <R>              ->      ( <exp> )  | identifier | integer   
void testTree(Node* node, int depth = 0);

Node* program();
Node* vars();
Node* block();
Node* stats();
Node* stat();
Node* in();
Node* out();
Node* cond();
Node* iter();
Node* assign();
Node* rel();
Node* exp();
Node* M();
Node* N();
Node* R();

Node* parser(istream& input); //istream alow us to use same input as scanner


#endif
