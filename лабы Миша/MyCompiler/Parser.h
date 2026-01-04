#pragma once

#include <string>
#include <iostream>
#include <vector>
#include "Hash.h"


using namespace std;

struct ASTNode {
    std::string nodeType;
    std::vector<shared_ptr<ASTNode>> children;
    string value;
    ASTNode(const string& t, const string& v = "") : nodeType(t), value(v) {}
    virtual ~ASTNode() {}
};


using ASTNodePtr = shared_ptr<ASTNode>;

static void printAST(const ASTNodePtr& node, int indent = 0) {
    if (!node) return;
    cout << string(indent, ' ') << node->nodeType;
    if (!node->value.empty()) cout << " (" << node->value << ")";
    cout << "\n";
    for (auto& c : node->children) printAST(c, indent + 2);
}

class Parser {
public:
    enum ParseStatus { Ok, NeedMore, Error };

    Parser() {
        pos = 0;
        root = nullptr;
    }

    void consumeToken(const Token& tk) {

        if (flag and tk.leksem != "procedure") {
            registerError("Syntax error: expected 'procedure'");
            flag = false;
        }
        else {
            if(flag and tk.leksem == "procedure")
                flag = false;
        }

        buffer.push_back(tk);
        parseProgress();
    }
    ASTNodePtr getRoot() const { return root; }
    const vector<string>& getErrors() const { return errors; }

    vector<Token> buffer;
    size_t pos;
    ASTNodePtr root;
    vector<string> errors;

    bool hasToken(size_t i = 0) const { return (pos + i) < buffer.size(); }
    const Token& tok(size_t i = 0) const { return buffer.at(pos + i); }

    ParseStatus acceptLexeme(const string& lex) {
        if (!hasToken()) return NeedMore;
        if (tok().leksem == lex) { ++pos; return Ok; }
        return Error;
    }

    ParseStatus acceptType(LeksemType t, Token* out = nullptr) {
        if (!hasToken()) return NeedMore;
        if (tok().type == t) {
            if (out) *out = tok();
            ++pos;
            return Ok;
        }
        return Error;
    }

    bool isKeyword(const string& kw) const {
        return hasToken() and tok().type == LeksemType::Key and tok().leksem == kw;
    }

    ParseStatus parseProcedure(ASTNodePtr& out) {

        size_t save = pos;
        ASTNodePtr node = make_shared<ASTNode>("Procedure");

        if (!hasToken()) { 
            pos = save; 
            return NeedMore; 
        }
        if (!isKeyword("procedure")) {
            pos = save;
            return Error;
        }
        ++pos;

        if (!hasToken()) { 
            pos = save;
            return NeedMore; 
        }
        if (tok().type != LeksemType::Name) {
            registerError("Syntax error: expected some Id (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error; 
        }
        node->children.push_back(make_shared<ASTNode>("ProcedureName", tok().leksem));
        ++pos;

        if (!hasToken()) { 
            pos = save; 
            return NeedMore; 
        }
        if (tok().leksem != ";") {
            registerError("Syntax error: expected ';' (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error; }
        ++pos;

        if (!hasToken()) { 
            pos = save; 
            return NeedMore; 
        }
        if (!isKeyword("begin")) {
            registerError("Syntax error: expected 'begin' (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error; 
        }
        ++pos;

        if (!hasToken()) { 
            pos = save; 
            return NeedMore; 
        }
        if (isKeyword("var")) {
            ASTNodePtr descs;
            auto r = parseDescriptions(descs);
            if (r == NeedMore) { 
                pos = save; 
                return NeedMore; 
            }
            if (r == Error) {
                registerError("Syntax error: descriptions error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                pos = save;
                return Error;
            }
            node->children.push_back(descs);
        }
        else {
            registerError("Syntax error: expected 'var' (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error;
        }

        ASTNodePtr ops;
        {
            auto r = parseOperators(ops);
            if (r == NeedMore) { 
                pos = save; 
                return NeedMore; 
            }
            if (r == Error) {
                registerError("Syntax error: operators error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                pos = save;
                return Error;
            }
            node->children.push_back(ops);
        }

        if (!hasToken()) { 
            pos = save; 
            return NeedMore; 
        }
        if (!isKeyword("end")) {
            registerError("Syntax error: expected 'end' (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        ++pos;

        out = node;
        root = node;
        return Ok;
    }

    ParseStatus parseDescriptions(ASTNodePtr& out) {

        size_t save = pos;
        if (!hasToken()) 
            return NeedMore;
        if (!isKeyword("var")) {
            registerError("Syntax error: expected 'var' (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        ++pos;
        ASTNodePtr node = make_shared<ASTNode>("Descriptions");

        ASTNodePtr list;
        auto r = parseDescrList(list);
        if (r == NeedMore) { 
            pos = save; 
            return NeedMore;
        }
        if (r == Error) {
            registerError("Syntax error: descrList error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error;
        }
        node->children.push_back(list);
        out = node;
        return Ok;
    }

    ParseStatus parseDescrList(ASTNodePtr& out) {
        size_t save = pos;
        ASTNodePtr node = make_shared<ASTNode>("DescrList");
        while (true) {
            ASTNodePtr d;
            auto r = parseDescr(d);
            if (r == NeedMore) { pos = save; return NeedMore; }
            if (r == Error) {
                if (node->children.empty()) {
                    registerError("Syntax error: descr error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                    pos = save; 
                    return Error;
                }
                break;
            }
            node->children.push_back(d);
            if (!hasToken()) 
                break; 
            if (tok().type != LeksemType::Name) 
                break;
        }
        out = node;
        return Ok;
    }

    ParseStatus parseDescr(ASTNodePtr& out) {
        size_t save = pos;
        ASTNodePtr node = make_shared<ASTNode>("Descr");

        ASTNodePtr vlist;
        auto r = parseVarList(vlist);
        if (r == NeedMore) { 
            pos = save; 
            return NeedMore; 
        }
        if (r == Error) {
            registerError("Syntax error: varList error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error;
        }
        node->children.push_back(vlist);

       
        if (!hasToken()) { pos = save; return NeedMore; }
        if (tok().leksem != ":") {
            registerError("Syntax error: expected ':' (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        ++pos;

       
        if (!hasToken()) { pos = save; return NeedMore; }
        if (!(tok().type == LeksemType::Key and tok().leksem == "integer")) {
            registerError("Syntax error: expected 'integer' (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        node->children.push_back(make_shared<ASTNode>("Type", "integer"));
        ++pos;

        // expect ';'
        if (!hasToken()) { pos = save; return NeedMore; }
        if (tok().leksem != ";") {
            registerError("Syntax error: expected ';' (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        ++pos;

        out = node;
        return Ok;
    }

    ParseStatus parseVarList(ASTNodePtr& out) {
        size_t save = pos;
        ASTNodePtr node = make_shared<ASTNode>("VarList");
        if (!hasToken()) return NeedMore;
        if (tok().type != LeksemType::Name) {
            registerError("Syntax error: expected name (line=" + to_string(tok().line) + ")");
            pos = save; 
            return Error; 
        }
        node->children.push_back(make_shared<ASTNode>("Id", tok().leksem));
        ++pos;
        while (hasToken() and tok().leksem == ",") {
            ++pos;
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().type != LeksemType::Name) {
                registerError("Syntax error: expected name (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            node->children.push_back(make_shared<ASTNode>("Id", tok().leksem));
            ++pos;
        }
        out = node;
        return Ok;
    }

    ParseStatus parseOperators(ASTNodePtr& out) {
        size_t save = pos;
        ASTNodePtr node = make_shared<ASTNode>("Operators");
        bool gotOne = false;
        while (true) {
            ASTNodePtr op;
            auto r = parseOp(op);
            if (r == NeedMore) { 
                pos = save; 
                return NeedMore; 
            }
            if (r == Error) {
                registerError("Syntax error: op error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                break;
            }
            node->children.push_back(op);
            gotOne = true;
            if (!hasToken()) break;
            if (!(tok().type == LeksemType::Name or (tok().type == LeksemType::Key and tok().leksem == "for")))
                break;
        }
        if (!gotOne) { 
            registerError("Syntax error: there is no even single operator");
            pos = save;
            return Error; 
        }
        out = node;
        return Ok;
    }

    ParseStatus parseOp(ASTNodePtr& out) {
        size_t save = pos;
        if (!hasToken()) return NeedMore;
        
        if (tok().type == LeksemType::Key and tok().leksem == "for") {
            ++pos;
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().type != LeksemType::Name) { pos = save; registerError("Syntax error: expected name (line=" + to_string(tok().line) + ")"); return Error; }
            string loopVar = tok().leksem;
            ++pos;
            
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().leksem != ":=") { pos = save; registerError("Syntax error: expected ':=' (line=" + to_string(tok().line) + ")"); return Error; }
            ++pos;
           
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().type != LeksemType::Const) { pos = save; registerError("Syntax error: expected constant (line=" + to_string(tok().line) + ")"); return Error; }
            string c1 = tok().leksem; ++pos;
            
            if (!hasToken()) { pos = save; return NeedMore; }
            if (!(tok().type == LeksemType::Key and tok().leksem == "to")) { pos = save; registerError("Syntax error: expected 'to' (line=" + to_string(tok().line) + ")"); return Error; }
            ++pos;
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().type != LeksemType::Const) { pos = save; registerError("Syntax error: expected constant (line=" + to_string(tok().line) + ")"); return Error; }
            string c2 = tok().leksem; ++pos;
            
            if (!hasToken()) { pos = save; return NeedMore; }
            if (!(tok().type == LeksemType::Key and tok().leksem == "do")) { pos = save; registerError("Syntax error: expected 'do' (line=" + to_string(tok().line) + ")"); return Error; }
            ++pos;
           
            if (!hasToken()) { pos = save; return NeedMore; }
            if (!(tok().type == LeksemType::Key and tok().leksem == "begin")) { pos = save; registerError("Syntax error: expected 'begin' (line=" + to_string(tok().line) + ")"); return Error; }
            ++pos;

          
            ASTNodePtr innerOps;
            auto r = parseOperators(innerOps);
            if (r == NeedMore) { pos = save; return NeedMore; }
            if (r == Error) {
                pos = save;
                registerError("Syntax error: operators error" + tok().leksem + " (line=" + to_string(tok().line) + ")");
                return Error;
            }

            if (!hasToken()) { pos = save; return NeedMore; }
            if (!(tok().type == LeksemType::Key and tok().leksem == "end")) {
                registerError("Syntax error: expected 'end' (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            ++pos;
            // expect ';'
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().leksem != ";") {
                registerError("Syntax error: expected ';' (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error;
            }
            ++pos;

            ASTNodePtr node = make_shared<ASTNode>("For");
            node->children.push_back(make_shared<ASTNode>("LoopVar", loopVar));
            node->children.push_back(make_shared<ASTNode>("FromConst", c1));
            node->children.push_back(make_shared<ASTNode>("ToConst", c2));
            node->children.push_back(innerOps);
            out = node;
            return Ok;
        }

        
        if (tok().type == LeksemType::Name) {
            string id = tok().leksem;
            ++pos;
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().leksem != ":=") {
                registerError("Syntax error: expected ':=' (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            ++pos;
            ASTNodePtr expr;
            auto r = parseExpr(expr);
            if (r == NeedMore) { pos = save; return NeedMore; }
            if (r == Error) {
                pos = save;
                registerError("Syntax error: expr error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                return Error;
            }
           
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().leksem != ";") {
                registerError("Syntax error: expected ';' (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            ++pos;
            ASTNodePtr node = make_shared<ASTNode>("Assign");
            node->children.push_back(make_shared<ASTNode>("Id", id));
            node->children.push_back(expr);
            out = node;
            return Ok;
        }

        registerError("Syntax error: expected name (line=" + to_string(tok().line) + ")");
        return Error;
    }

    ParseStatus parseExpr(ASTNodePtr& out) {
        size_t save = pos;
        ASTNodePtr left;
        auto r = parseSimpleExpr(left);
        if (r == NeedMore) { pos = save; return NeedMore; }
        if (r == Error) {
            registerError("Syntax error: simpleExpr error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
            pos = save;
            return Error;
        }
        if (!hasToken()) { out = left; return Ok; }
        if (tok().leksem == "+" or tok().leksem == "-") {
            string op = tok().leksem;
            ++pos;
            ASTNodePtr right;
            auto r2 = parseExpr(right);
            if (r2 == NeedMore) { pos = save; return NeedMore; }
            if (r2 == Error) {
                registerError("Syntax error: expr error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            ASTNodePtr node = make_shared<ASTNode>("BinOp", op);
            node->children.push_back(left);
            node->children.push_back(right);
            out = node;
            return Ok;
        }
        out = left;
        return Ok;
    }

    ParseStatus parseSimpleExpr(ASTNodePtr& out) {
        size_t save = pos;
        if (!hasToken()) return NeedMore;
        if (tok().type == LeksemType::Name) {
            out = make_shared<ASTNode>("Id", tok().leksem);
            ++pos;
            return Ok;
        }
        if (tok().type == LeksemType::Const) {
            out = make_shared<ASTNode>("Const", tok().leksem);
            ++pos;
            return Ok;
        }
        if (tok().leksem == "(") {
            ++pos;
            ASTNodePtr e;
            auto r = parseExpr(e);
            if (r == NeedMore) { pos = save; return NeedMore; }
            if (r == Error) { 
                pos = save; 
                registerError("Syntax error: expr error " + tok().leksem + " (line=" + to_string(tok().line) + ")");
                return Error; 
            }
            if (!hasToken()) { pos = save; return NeedMore; }
            if (tok().leksem != ")") {
                registerError("Syntax error: expected ')' (line=" + to_string(tok().line) + ")");
                pos = save; 
                return Error; 
            }
            ++pos;
            out = e;
            return Ok;
        }

        registerError("Syntax error: expected '(' (line=" + to_string(tok().line) + ")");
        return Error;
    }

    void parseProgress() {

        if (root) 
            return;

        size_t beforePos = pos;
        auto r = parseProcedure(root);
        if (r == Ok) {
            buffer.clear();
            pos = 0;
            cout << "Successfully parsed procedure. AST root set.\n";
        }
        else 
            if (r == NeedMore) {}
            else { 
            
                if (hasToken()) {
                    ++pos;
                
                    if (pos > 50) {
                        buffer.erase(buffer.begin(), buffer.begin() + pos);
                        pos = 0;
                    }
                
                    if (pos < buffer.size()) {
                        parseProgress();
                    }
                }
            }

    }

    bool flag = true;

    void registerError(std::string msg) {
        errors.push_back(msg);
    }
};