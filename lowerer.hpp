#ifndef LOWERER_HPP
#define LOWERER_HPP

#include <map>
#include <set>
#include <string>

#include "visitor.hpp"
#include "lir.hpp"

struct TvLabel { LIR::BbId name; };
using TranslationItem = std::variant<
    TvLabel,
    LIR::Inst,
    LIR::Terminal
>;

class Lowerer : public Visitor {
public:
    Lowerer() = default;

    // Main entry point
    std::unique_ptr<LIR::Program> lower(AST::Program* ast_prog);

    void visit(AST::Program* n) override;
    void visit(AST::StructDef* n) override;
    void visit(AST::FunctionDef* n) override;
    void visit(AST::Extern* n) override;
    void visit(AST::Decl* n) override;

    // Stmt
    void visit(AST::Stmts* n) override;
    void visit(AST::Assign* n) override;
    void visit(AST::CallStmt* n) override;
    void visit(AST::If* n) override;
    void visit(AST::While* n) override;
    void visit(AST::Break* n) override;
    void visit(AST::Continue* n) override;
    void visit(AST::Return* n) override;

    // Exp
    void visit(AST::Val* n) override;
    void visit(AST::Num* n) override;
    void visit(AST::NilExp* n) override;
    void visit(AST::Select* n) override;
    void visit(AST::UnOp* n) override;
    void visit(AST::BinOp* n) override;
    void visit(AST::NewSingle* n) override;
    void visit(AST::NewArray* n) override;
    void visit(AST::CallExp* n) override;
    
    // Place (Places are visited by Val, ArrayAccess, FieldAccess, etc.)
    void visit(AST::Id* n) override;
    void visit(AST::Deref* n) override;
    void visit(AST::ArrayAccess* n) override;
    void visit(AST::FieldAccess* n) override;

    // Other
    void visit(AST::FunCall* n) override;


private:
    std::unique_ptr<LIR::Program> m_lir_prog;
    LIR::Function* m_current_fun = nullptr;
    std::vector<TranslationItem> m_tv;
    
    LIR::VarId m_last_result_id; 

    int m_label_counter = 0;
    int m_tmp_counter = 0;
    
    std::map<LIR::VarId, int> m_const_values;

    std::vector<LIR::BbId> m_loop_hdr_stack;
    std::vector<LIR::BbId> m_loop_end_stack;

    std::map<std::string, std::vector<LIR::VarId>> m_released_inner_vars;
    std::map<std::string, std::vector<LIR::VarId>> m_released_non_inner_vars;

    LIR::VarId lower_exp(AST::Exp* exp);
    LIR::VarId lower_place(AST::Place* place);
    void lower_stmt(AST::Stmt* stmt);

    LIR::VarId fresh_inner_var(LIR::TypePtr type);
    LIR::VarId fresh_non_inner_var(LIR::TypePtr type);

    void release(std::vector<LIR::VarId> vars);

    LIR::VarId const_var(int n);

    LIR::BbId new_label();

    LIR::TypePtr typeof_var(LIR::VarId id);
    LIR::TypePtr typeof_field(LIR::StructId sid, LIR::FieldId fid);
    LIR::TypePtr typeof_array_element(LIR::TypePtr arr_type);
    LIR::TypePtr typeof_ptr_element(LIR::TypePtr ptr_type);    
    LIR::TypePtr typeof_func_ret(LIR::TypePtr fn_type);

    void build_cfg();
    void remove_unreachable_blocks();
    
    LIR::TypePtr convert_type(const std::shared_ptr<AST::Type>& ast_type);
    
    LIR::ArithmeticOperator convert_arith_op(AST::BinaryOp op);    
    LIR::RelationalOperator convert_rel_op(AST::BinaryOp op);
};

#endif
