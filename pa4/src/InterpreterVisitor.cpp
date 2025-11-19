#include "InterpreterVisitor.h"

std::any InterpreterVisitor::visitProgram(CalculatorParser::ProgramContext *ctx)
{
    if (hasError)
        return std::any();
    return visitChildren(ctx);
}

std::any InterpreterVisitor::visitStatement(CalculatorParser::StatementContext *ctx)
{
    if (hasError)
        return std::any();
    return visitChildren(ctx);
}

std::any InterpreterVisitor::visitAssignment(CalculatorParser::AssignmentContext *ctx)
{
    if (hasError)
        return std::any();
    std::string varName = ctx->ID()->getText();
    int value = evaluateExpr(ctx->expr());
    symbolTable.addSymbol(varName, value);
    return std::any();
}

std::any InterpreterVisitor::visitBlock(CalculatorParser::BlockContext *ctx)
{
    if (hasError)
        return std::any();
    symbolTable.enterScope();
    visitChildren(ctx);
    symbolTable.exitScope();
    return std::any();
}

std::any InterpreterVisitor::visitPrintStmt(CalculatorParser::PrintStmtContext *ctx)
{
    if (hasError)
        return std::any();
    int value = evaluateExpr(ctx->expr());
    // 检查表达式求值是否出错
    if (hasError)
        return std::any();
    std::cout << value << std::endl;
    return std::any();
}

std::any InterpreterVisitor::visitIntExpr(CalculatorParser::IntExprContext *ctx)
{
    if (hasError)
        return std::any();
    return std::stoi(ctx->INT()->getText());
}

std::any InterpreterVisitor::visitMulExpr(CalculatorParser::MulExprContext *ctx)
{
    if (hasError)
        return std::any();
    int left = evaluateExpr(ctx->expr(0));
    int right = evaluateExpr(ctx->expr(1));
    if (ctx->MUL())
    {
        return left * right;
    }
    else if (ctx->DIV())
    {
        if (right == 0)
        {
            hasError = true;
            // setError("Division by zero", ctx->getStart()->getLine());
            return std::any();
        }
        return left / right;
    }
    else if (ctx->MOD())
    {
        if (right == 0)
        {
            hasError = true;
            // setError("Modulo by zero", ctx->getStart()->getLine());
            return std::any();
        }
        return left % right;
    }
    return 0; // 不应到达这里
}

std::any InterpreterVisitor::visitLvalExpr(CalculatorParser::LvalExprContext *ctx)
{
    if (hasError)
        return std::any();
    std::string varName = ctx->ID()->getText();
    int value;
    if (!symbolTable.findSymbol(varName, value))
    {
        setError("Undefined symbol '" + varName + "'", ctx->getStart()->getLine());
        return std::any();
    }
    return value;
}

std::any InterpreterVisitor::visitParenExpr(CalculatorParser::ParenExprContext *ctx)
{
    if (hasError)
        return std::any();
    return evaluateExpr(ctx->expr());
}

std::any InterpreterVisitor::visitPlusExpr(CalculatorParser::PlusExprContext *ctx)
{
    if (hasError)
        return std::any();
    int left = evaluateExpr(ctx->expr(0));
    int right = evaluateExpr(ctx->expr(1));
    if (ctx->PLUS())
    {
        return left + right;
    }
    else if (ctx->MINUS())
    {
        return left - right;
    }
    return 0; // 不应到达这里
}

int InterpreterVisitor::evaluateExpr(CalculatorParser::ExprContext *ctx)
{
    if (hasError)
        return 0;
    std::any result = ctx->accept(this);
    // 检查是否为空（可能是错误状态下的返回）
    if (!result.has_value())
    {
        hasError = true;
        // setError("Expression evaluation returned no value", ctx->getStart()->getLine());
        return 0;
    }
    // 检查类型是否为int
    if (result.type() != typeid(int))
    {
        hasError = true;
        // setError("Expression result is not an integer", ctx->getStart()->getLine());
        return 0;
    }
    // 安全转换
    return std::any_cast<int>(result);
}

void InterpreterVisitor::setError(const std::string &msg, int line)
{
    // 只记录第一个错误
    if (!hasError)
    {
        hasError = true;
        errorMsg = "Error: " + msg + " at line " + std::to_string(line);
    }
}