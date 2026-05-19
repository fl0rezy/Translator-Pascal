#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <any>
#include "antlr4-runtime.h"
#include "PascalLexer.h"
#include "PascalParser.h"
#include "PascalBaseVisitor.h"

using namespace antlr4;

class Translator : public PascalBaseVisitor {
public:
    std::unordered_map<std::string, int> memory;

    std::any visitProg(PascalParser::ProgContext* ctx) override {
        return visitChildren(ctx);
    }

    std::any visitStatement(PascalParser::StatementContext* ctx) override {
        return visitChildren(ctx);
    }

    std::any visitAssignment(PascalParser::AssignmentContext* ctx) override {
        std::string name = ctx->ID()->getText();
        int value = std::any_cast<int>(visit(ctx->expr()));
        memory[name] = value;
        std::cout << name << " = " << value << std::endl;
        return {};
    }

    std::any visitExpr(PascalParser::ExprContext* ctx) override {
        if (ctx->PLUS()) {
            int left = std::any_cast<int>(visit(ctx->expr()));
            int right = std::any_cast<int>(visit(ctx->term()));
            return left + right;
        }
        if (ctx->MINUS()) {
            int left = std::any_cast<int>(visit(ctx->expr()));
            int right = std::any_cast<int>(visit(ctx->term()));
            return left - right;
        }
        return visit(ctx->term());
    }

    std::any visitTerm(PascalParser::TermContext* ctx) override {
        if (ctx->MUL()) {
            int left = std::any_cast<int>(visit(ctx->term()));
            int right = std::any_cast<int>(visit(ctx->factor()));
            return left * right;
        }
        if (ctx->DIV()) {
            int left = std::any_cast<int>(visit(ctx->term()));
            int right = std::any_cast<int>(visit(ctx->factor()));
            if (right == 0) {
                std::cerr << "Division by zero!" << std::endl;
                return 0;
            }
            return left / right;
        }
        return visit(ctx->factor());
    }

    std::any visitFactor(PascalParser::FactorContext* ctx) override {
        if (ctx->NUMBER()) {
            return std::stoi(ctx->NUMBER()->getText());
        }
        if (ctx->ID()) {
            std::string name = ctx->ID()->getText();
            return memory[name];
        }
        return visit(ctx->expr());
    }

    std::any visitCond(PascalParser::CondContext* ctx) override {
        int left = std::any_cast<int>(visit(ctx->expr(0)));
        int right = std::any_cast<int>(visit(ctx->expr(1)));
        if (ctx->GT()) return left > right;
        if (ctx->LT()) return left < right;
        return false;
    }

    std::any visitIfStat(PascalParser::IfStatContext* ctx) override {
        if (std::any_cast<bool>(visit(ctx->cond()))) {
            visit(ctx->statement(0));
        }
        else if (ctx->ELSE()) {
            visit(ctx->statement(1));
        }
        return {};
    }

    std::any visitWhileStat(PascalParser::WhileStatContext* ctx) override {
        while (std::any_cast<bool>(visit(ctx->cond()))) {
            visit(ctx->statement());
        }
        return {};
    }

    std::any visitCompoundStat(PascalParser::CompoundStatContext* ctx) override {
        for (auto* stmt : ctx->statement()) {
            visit(stmt);
        }
        return {};
    }
};


int main() {
    std::ifstream file("C:/Users/Dmitro/source/repos/PascalTranslator/x64/Release/program.pas");
    if (!file.is_open()) {
        std::cerr << "Error" << std::endl;
        system("pause");
        return 1;
    }

    std::string code((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());

    ANTLRInputStream input(code);
    PascalLexer lexer(&input);
    CommonTokenStream tokens(&lexer);
    PascalParser parser(&tokens);

    auto* tree = parser.prog();

    Translator translator;
    translator.visit(tree);

    system("pause");
    return 0;
}