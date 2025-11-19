#pragma once

#include "CalculatorBaseVisitor.h"
#include "SymbolTable.h"
#include <memory>
#include <sstream>

class InterpreterVisitor : public CalculatorBaseVisitor
{
private:
    SymbolTable symbolTable; // 符号表管理变量
    bool hasError;           // 标记是否发生错误
    std::string errorMsg;    // 错误信息

public:
    InterpreterVisitor() : hasError(false) {}

    bool encounteredError() const { return hasError; }
    std::string getErrorMsg() const { return errorMsg; }

    virtual std::any visitProgram(CalculatorParser::ProgramContext *ctx) override;
    virtual std::any visitStatement(CalculatorParser::StatementContext *ctx) override;
    virtual std::any visitAssignment(CalculatorParser::AssignmentContext *ctx) override;
    virtual std::any visitBlock(CalculatorParser::BlockContext *ctx) override;
    virtual std::any visitPrintStmt(CalculatorParser::PrintStmtContext *ctx) override;
    virtual std::any visitIntExpr(CalculatorParser::IntExprContext *ctx) override;
    virtual std::any visitMulExpr(CalculatorParser::MulExprContext *ctx) override;
    virtual std::any visitLvalExpr(CalculatorParser::LvalExprContext *ctx) override;
    virtual std::any visitParenExpr(CalculatorParser::ParenExprContext *ctx) override;
    virtual std::any visitPlusExpr(CalculatorParser::PlusExprContext *ctx) override;

private:
    // 辅助函数：计算表达式并返回结果
    int evaluateExpr(CalculatorParser::ExprContext *ctx);
    // 设置错误信息
    void setError(const std::string &msg, int line);
};