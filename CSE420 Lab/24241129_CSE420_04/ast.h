#ifndef AST_H
#define AST_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <map>

using namespace std;

class ASTNode {
public:
    virtual ~ASTNode() {}
    virtual string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp, int& temp_count, int& label_count) const = 0;
};

// Expression node types

class ExprNode : public ASTNode {
protected:
    string node_type; // Type information (int, float, void, etc.)
public:
    ExprNode(string type) : node_type(type) {}
    virtual string get_type() const { return node_type; }
};

// Variable node (for ID references)

class VarNode : public ExprNode {
private:
    string name;
    ExprNode* index; // For array access, nullptr for simple variables

public:
    VarNode(string name, string type, ExprNode* idx = nullptr)
        : ExprNode(type), name(name), index(idx) {}
    
    ~VarNode() { if(index) delete index; }
    
    bool has_index() const { return index != nullptr; }
    
    string generate_index_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                              int& temp_count, int& label_count) const {
        // TODO: Implement this method
        // Should generate code to calculate the array index and return the temp variable
         if (index) {
            return index->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        return "";
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for variable access or array access
        if (index) {
            // Array access:  generate code for index first
            string idx_temp = index->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            string result = "t" + to_string(temp_count++);
            outcode << result << " = " << name << "[" << idx_temp << "]" << endl;
            return result;
        } else {
            // Simple variable - create a temp and assign
            string result = "t" + to_string(temp_count++);
            outcode << result << " = " << name << endl;
            return result;
        }
    }
    
    string get_name() const { return name; }

    // Helper method to get the array access string for assignment (left-hand side)
    string get_array_access(ofstream& outcode, map<string, string>& symbol_to_temp,
                           int& temp_count, int& label_count) const {
        if (index) {
            string idx_temp = index->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            return name + "[" + idx_temp + "]";
        }
        return name;
    }

    // For left-hand side of assignment - don't generate temp, just return name
    string get_lhs_name(ofstream& outcode, map<string, string>& symbol_to_temp,
                       int& temp_count, int& label_count) const {
        if (index) {
            string idx_temp = index->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            return name + "[" + idx_temp + "]";
        }
        return name;
    }
};

// Constant node

class ConstNode : public ExprNode {
private:
    string value;

public:
    ConstNode(string val, string type) : ExprNode(type), value(val) {}
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for constant values

        // For constants, create a temp variable
        string result = "t" + to_string(temp_count++);
        outcode << result << " = " << value << endl;
        return result;
    }
    string get_value() const { return value; }
};

// Binary operation node

class BinaryOpNode : public ExprNode {
private:
    string op;
    ExprNode* left;
    ExprNode* right;

public:
    BinaryOpNode(string op, ExprNode* left, ExprNode* right, string result_type)
        : ExprNode(result_type), op(op), left(left), right(right) {}
    
    ~BinaryOpNode() {
        delete left;
        delete right;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for binary operations

        // Generate code for left and right operands
        string left_temp = left->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        string right_temp = right->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        // Create a new temporary for the result
        string result = "t" + to_string(temp_count++);
        
        // Handle logical operators specially
        if (op == "&&") {
            // Short-circuit AND
            string label_false = "L" + to_string(label_count++);
            string label_end = "L" + to_string(label_count++);
            
            outcode << "if " << left_temp << " == 0 goto " << label_false << endl;
            outcode << "if " << right_temp << " == 0 goto " << label_false << endl;
            outcode << result << " = 1" << endl;
            outcode << "goto " << label_end << endl;
            outcode << label_false << ":" << endl;
            outcode << result << " = 0" << endl;
            outcode << label_end << ":" << endl;
        } else if (op == "||") {
            // Short-circuit OR
            string label_true = "L" + to_string(label_count++);
            string label_end = "L" + to_string(label_count++);
            
            outcode << "if " << left_temp << " goto " << label_true << endl;
            outcode << "if " << right_temp << " goto " << label_true << endl;
            outcode << result << " = 0" << endl;
            outcode << "goto " << label_end << endl;
            outcode << label_true << ":" << endl;
            outcode << result << " = 1" << endl;
            outcode << label_end << ":" << endl;
        } else if (op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=") {
            // Relational operators - result is 0 or 1
            string label_true = "L" + to_string(label_count++);
            string label_end = "L" + to_string(label_count++);
            
            outcode << "if " << left_temp << " " << op << " " << right_temp << " goto " << label_true << endl;
            outcode << result << " = 0" << endl;
            outcode << "goto " << label_end << endl;
            outcode << label_true << ":" << endl;
            outcode << result << " = 1" << endl;
            outcode << label_end << ":" << endl;
        } else {
            // Arithmetic operators:  +, -, *, /, %
            outcode << result << " = " << left_temp << " " << op << " " << right_temp << endl;
        }
        
        return result;
    }
};

// Unary operation node

class UnaryOpNode : public ExprNode {
private:
    string op;
    ExprNode* expr;

public:
    UnaryOpNode(string op, ExprNode* expr, string result_type)
        : ExprNode(result_type), op(op), expr(expr) {}
    
    ~UnaryOpNode() { delete expr; }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for unary operations
        string expr_temp = expr->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        string result = "t" + to_string(temp_count++);
        
        if (op == "! ") {
            // Logical NOT
            string label_true = "L" + to_string(label_count++);
            string label_end = "L" + to_string(label_count++);
            
            outcode << "if " << expr_temp << " == 0 goto " << label_true << endl;
            outcode << result << " = 0" << endl;
            outcode << "goto " << label_end << endl;
            outcode << label_true << ":" << endl;
            outcode << result << " = 1" << endl;
            outcode << label_end << ":" << endl;
        } else if (op == "-") {
            // Unary minus
            outcode << result << " = 0 - " << expr_temp << endl;
        } else if (op == "+") {
            // Unary plus - just return the expression
            return expr_temp;
        }
        
        return result;
    }
};

// Assignment node

class AssignNode : public ExprNode {
private:
    VarNode* lhs;
    ExprNode* rhs;

public:
    AssignNode(VarNode* lhs, ExprNode* rhs, string result_type)
        : ExprNode(result_type), lhs(lhs), rhs(rhs) {}
    
    ~AssignNode() {
        delete lhs;
        delete rhs;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for assignment operations
        // Generate code for right-hand side first
        string rhs_temp = rhs->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        // Get the left-hand side (may include array index)
        string lhs_str = lhs->get_lhs_name(outcode, symbol_to_temp, temp_count, label_count);
        
        // Generate assignment
        outcode << lhs_str << " = " << rhs_temp << endl;
        
        return lhs_str;
    }
};

// Statement node types

class StmtNode : public ASTNode {
public:
    virtual string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                                int& temp_count, int& label_count) const = 0;
};

// Expression statement node

class ExprStmtNode : public StmtNode {
private:
    ExprNode* expr;

public:
    ExprStmtNode(ExprNode* e) : expr(e) {}
    ~ExprStmtNode() { if(expr) delete expr; }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for expression statements
        if (expr) {
            expr->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        return "";
    }
};

// Block (compound statement) node

class BlockNode : public StmtNode {
private:
    vector<StmtNode*> statements;

public:
    ~BlockNode() {
        for (auto stmt : statements) {
            delete stmt;
        }
    }
    
    void add_statement(StmtNode* stmt) {
        if (stmt) statements.push_back(stmt);
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for all statements in the block
        for (auto stmt : statements) {
            stmt->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        return "";
    }
};

// If statement node

class IfNode : public StmtNode {
private:
    ExprNode* condition;
    StmtNode* then_block;
    StmtNode* else_block; // nullptr if no else part

public:
    IfNode(ExprNode* cond, StmtNode* then_stmt, StmtNode* else_stmt = nullptr)
        : condition(cond), then_block(then_stmt), else_block(else_stmt) {}
    
    ~IfNode() {
        delete condition;
        delete then_block;
        if (else_block) delete else_block;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for if-else statements
        // Generate code for condition
        string cond_temp = condition->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        if (else_block) {
            // if-else statement
            string label_else = "L" + to_string(label_count++);
            string label_end = "L" + to_string(label_count++);
            
            // If condition is false, jump to else
            outcode << "if " << cond_temp << " == 0 goto " << label_else << endl;
            
            // Then block
            then_block->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            outcode << "goto " << label_end << endl;
            
            // Else block
            outcode << label_else << ":" << endl;
            else_block->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            
            // End label
            outcode << label_end << ":" << endl;
        } else {
            // if statement without else
            string label_end = "L" + to_string(label_count++);
            
            // If condition is false, jump to end
            outcode << "if " << cond_temp << " == 0 goto " << label_end << endl;
            
            // Then block
            then_block->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            
            // End label
            outcode << label_end << ":" << endl;
        }
        
        return "";
    }
};

// While statement node

class WhileNode : public StmtNode {
private:
    ExprNode* condition;
    StmtNode* body;

public:
    WhileNode(ExprNode* cond, StmtNode* body_stmt)
        : condition(cond), body(body_stmt) {}
    
    ~WhileNode() {
        delete condition;
        delete body;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for while loops
        string label_start = "L" + to_string(label_count++);
        string label_end = "L" + to_string(label_count++);
        
        // Start label
        outcode << label_start << ":" << endl;
        
        // Generate code for condition
        string cond_temp = condition->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        // If condition is false, jump to end
        outcode << "if " << cond_temp << " == 0 goto " << label_end << endl;
        
        // Loop body
        body->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        // Jump back to start
        outcode << "goto " << label_start << endl;
        
        // End label
        outcode << label_end << ":" << endl;
        
        return "";
    }
};

// For statement node

class ForNode : public StmtNode {
private:
    ExprNode* init;
    ExprNode* condition;
    ExprNode* update;
    StmtNode* body;

public:
    ForNode(ExprNode* init_expr, ExprNode* cond_expr, ExprNode* update_expr, StmtNode* body_stmt)
        : init(init_expr), condition(cond_expr), update(update_expr), body(body_stmt) {}
    
    ~ForNode() {
        if (init) delete init;
        if (condition) delete condition;
        if (update) delete update;
        delete body;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for for loops
        string label_start = "L" + to_string(label_count++);
        string label_end = "L" + to_string(label_count++);
        
        // Initialization
        if (init) {
            init->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        
        // Start label
        outcode << label_start << ":" << endl;
        
        // Condition
        if (condition) {
            string cond_temp = condition->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            outcode << "if " << cond_temp << " == 0 goto " << label_end << endl;
        }
        
        // Loop body
        body->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        
        // Update
        if (update) {
            update->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        
        // Jump back to start
        outcode << "goto " << label_start << endl;
        
        // End label
        outcode << label_end << ":" << endl;

        return "";
    }
};

// Return statement node

class ReturnNode : public StmtNode {
private:
    ExprNode* expr;

public:
    ReturnNode(ExprNode* e) : expr(e) {}
    ~ReturnNode() { if (expr) delete expr; }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for return statements
        if (expr) {
            string expr_temp = expr->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            outcode << "return " << expr_temp << endl;
        } else {
            outcode << "return" << endl;
        }
        return "";
    }
};

// Declaration node

class DeclNode : public StmtNode {
private:
    string type;
    vector<pair<string, int>> vars; // Variable name and array size (0 for regular vars)

public:
    DeclNode(string t) : type(t) {}
    
    void add_var(string name, int array_size = 0) {
        vars.push_back(make_pair(name, array_size));
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for variable declarations
        // Generate declaration comments
        for (auto& var : vars) {
            if (var.second > 0) {
                outcode << "// Declaration:  " << type << " " << var.first << "[" << var.second << "]" << endl;
            } else {
                outcode << "// Declaration: " << type << " " << var.first << endl;
            }
        }

        return "";
    }
    
    string get_type() const { return type; }
    const vector<pair<string, int>>& get_vars() const { return vars; }
};

// Function declaration node

class FuncDeclNode : public ASTNode {
private:
    string return_type;
    string name;
    vector<pair<string, string>> params; // Parameter type and name
    BlockNode* body;

public:
    FuncDeclNode(string ret_type, string n) : return_type(ret_type), name(n), body(nullptr) {}
    ~FuncDeclNode() { if (body) delete body; }
    
    void add_param(string type, string name) {
        params.push_back(make_pair(type, name));
    }
    
    void set_body(BlockNode* b) {
        body = b;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for function declarations
        // Function header comment
        outcode << "// Function:  " << return_type << " " << name << "(";
        for (int i = 0; i < params.size(); i++) {
            outcode << params[i].first << " " << params[i].second;
            if (i < params.size() - 1) outcode << ", ";
        }
        outcode << ")" << endl;
        
        // Generate code for function body
        if (body) {
            body->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        
        outcode << endl;
        
        return "";
    }
};

// Helper class for function arguments

class ArgumentsNode : public ASTNode {
private:
    vector<ExprNode*> args;

public:
    ~ArgumentsNode() {
        // Don't delete args here - they'll be transferred to FuncCallNode
    }
    
    void add_argument(ExprNode* arg) {
        if (arg) args.push_back(arg);
    }
    
    ExprNode* get_argument(int index) const {
        if (index >= 0 && index < args.size()) {
            return args[index];
        }
        return nullptr;
    }
    
    size_t size() const {
        return args.size();
    }
    
    const vector<ExprNode*>& get_arguments() const {
        return args;
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // This node doesn't generate code directly
        return "";
    }
};

// Function call node

class FuncCallNode : public ExprNode {
private:
    string func_name;
    vector<ExprNode*> arguments;

public:
    FuncCallNode(string name, string result_type)
        : ExprNode(result_type), func_name(name) {}
    
    ~FuncCallNode() {
        for (auto arg : arguments) {
            delete arg;
        }
    }
    
    void add_argument(ExprNode* arg) {
        if (arg) arguments.push_back(arg);
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for function calls
        
        // Generate code for each argument and push them
        vector<string> arg_temps;
        for (auto arg : arguments) {
            string arg_temp = arg->generate_code(outcode, symbol_to_temp, temp_count, label_count);
            arg_temps.push_back(arg_temp);
        }
        
        // Output param instructions
        for (int i = 0; i < arg_temps.size(); i++) {
            outcode << "param " << arg_temps[i] << endl;
        }
        
        // Call the function
        string result = "t" + to_string(temp_count++);
        outcode << result << " = call " << func_name << ", " << arguments.size() << endl;
        return result;
    }
};

// Print statement node (for printf)
class PrintNode : public StmtNode {
private:
    string var_name;

public:
    PrintNode(string name) : var_name(name) {}
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        outcode << "print " << var_name << endl;
        return "";
    }
};

// Program node (root of AST)

class ProgramNode : public ASTNode {
private:
    vector<ASTNode*> units;

public:
    ~ProgramNode() {
        for (auto unit : units) {
            delete unit;
        }
    }
    
    void add_unit(ASTNode* unit) {
        if (unit) units.push_back(unit);
    }
    
    string generate_code(ofstream& outcode, map<string, string>& symbol_to_temp,
                        int& temp_count, int& label_count) const override {
        // TODO: Implement this method
        // Should generate code for the entire program

        // Generate code for all units
        for (auto unit : units) {
            unit->generate_code(outcode, symbol_to_temp, temp_count, label_count);
        }
        
        return "";
    }
};

#endif // AST_H