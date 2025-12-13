#ifndef VISITOR_HPP
#define VISITOR_HPP

namespace AST {

// Node
struct Node;

// Declarations
struct Decl;

// Expressions
struct Exp;
struct Val;
struct Num;
struct NilExp;
struct Select;
struct UnOp;
struct BinOp;
struct NewSingle;
struct NewArray;
struct CallExp;

// Places
struct Place;
struct Id;
struct Deref;
struct ArrayAccess;
struct FieldAccess;

// Function call
struct FunCall;

// Statements
struct Stmt;
struct Stmts;
struct Assign;
struct CallStmt;
struct If;
struct While;
struct Break;
struct Continue;
struct Return;

// High level nodes
struct StructDef;
struct Extern;
struct FunctionDef;
struct Program;

}

class Visitor {
public:
    virtual ~Visitor() = default;

    virtual void visit(AST::Program *n) = 0;
    virtual void visit(AST::StructDef *n) = 0;
    virtual void visit(AST::FunctionDef *n) = 0;
    virtual void visit(AST::Extern *n) = 0;
    virtual void visit(AST::Decl *n) = 0;

    virtual void visit(AST::Stmts *n) = 0;
    virtual void visit(AST::Assign *n) = 0;
    virtual void visit(AST::CallStmt *n) = 0;
    virtual void visit(AST::If *n) = 0;
    virtual void visit(AST::While *n) = 0;
    virtual void visit(AST::Break *n) = 0;
    virtual void visit(AST::Continue *n) = 0;
    virtual void visit(AST::Return *n) = 0;

    virtual void visit(AST::Val *n) = 0;
    virtual void visit(AST::Num *n) = 0;
    virtual void visit(AST::NilExp *n) = 0;
    virtual void visit(AST::Select *n) = 0;
    virtual void visit(AST::UnOp *n) = 0;
    virtual void visit(AST::BinOp *n) = 0;
    virtual void visit(AST::NewSingle *n) = 0;
    virtual void visit(AST::NewArray *n) = 0;
    virtual void visit(AST::CallExp *n) = 0;
    
    virtual void visit(AST::Id* n) = 0;
    virtual void visit(AST::Deref *n) = 0;
    virtual void visit(AST::ArrayAccess *n) = 0;
    virtual void visit(AST::FieldAccess *n) = 0;

    virtual void visit(AST::FunCall *n) = 0;
};

#endif
