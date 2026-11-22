from enum import Enum, auto
from dataclasses import dataclass
import sys
import os

class tokenDefs(Enum):
    INT = auto()
    BOOL = auto()
    IF = auto()
    PRINT = auto()
    EQUAL = auto()
    EQUAL_EQUAL = auto()
    SEMICOLON = auto()
    LBRACE = auto()
    RBRACE = auto()
    LPAREN = auto()
    RPAREN = auto()
    IDENTIFIER = auto()
    INT_LITERAL = auto()
    EOF = auto()
    TRUE = auto()
    FALSE = auto()
    LESS = auto()
    GREATER = auto()
    LESSEQ = auto()
    GREATEQ = auto()
    NOTEQ = auto()
    INPUT = auto()
    STR = auto()
    STR_LITERAL = auto()
    ELSE = auto()
    ELF = auto()
    WHILE = auto()
    PLUS = auto()
    MINUS = auto()
    MULT = auto()
    DIV = auto()
    AND = auto()
    OR = auto()
    NOT = auto()
    FN = auto()
    VOID = auto()
    COMMA = auto()
    RETURN = auto()
    TILDE = auto()
    INCLUDE = auto()
    FLOAT = auto()
    FLOAT_LITERAL = auto()
    LBRACKET = auto()
    RBRACKET = auto()
    AUTO = auto()
    DOT = auto()
    ARRAY = auto()



KEYWORDS = {
    "int": tokenDefs.INT,
    "print": tokenDefs.PRINT,
    "bool": tokenDefs.BOOL,
    "if": tokenDefs.IF,
    "true": tokenDefs.TRUE,
    "false": tokenDefs.FALSE,
    "input": tokenDefs.INPUT,
    "str": tokenDefs.STR,
    "elf": tokenDefs.ELF,
    "else": tokenDefs.ELSE,
    "while": tokenDefs.WHILE,
    "fn": tokenDefs.FN,
    "void": tokenDefs.VOID,
    "return": tokenDefs.RETURN,
    "include": tokenDefs.INCLUDE,
    "float": tokenDefs.FLOAT,
    "auto": tokenDefs.AUTO
}

@dataclass
class token:
    type: tokenDefs
    lexeme: str

# type[len] name = [];
def tokenize(src: str) -> list[token]:
    tokens = []
    i = 0
    while i < len(src):
        char = src[i]
        if char in " \n\t\r":
            i += 1
        elif char == "/":
            if src[i + 1] == "*":
                while i < len(src) and src[i] != "\n":
                    i += 1
            else:
                tokens.append(token(tokenDefs.DIV, "/"))
                i += 1
        elif char == ";":
            tokens.append(token(tokenDefs.SEMICOLON, ";"))
            i += 1
        elif char == "[":
            tokens.append(token(tokenDefs.LBRACKET, "["))
            i += 1
        elif char == "]":
            tokens.append(token(tokenDefs.RBRACKET, "]"))
            i += 1
        elif char == ".":
            tokens.append(token(tokenDefs.DOT, "."))
            i += 1
        elif char == "{":
            tokens.append(token(tokenDefs.LBRACE, "{"))
            i += 1
        elif char == "}":
            tokens.append(token(tokenDefs.RBRACE, "}"))
            i += 1
        elif char == "(":
            tokens.append(token(tokenDefs.LPAREN, "("))
            i += 1
        elif char == ")":
            tokens.append(token(tokenDefs.RPAREN, ")"))
            i += 1
        elif char == "+":
            tokens.append(token(tokenDefs.PLUS, "+"))
            i += 1
        elif char == "-":
            tokens.append(token(tokenDefs.MINUS, "-"))
            i += 1
        elif char == "*":
            tokens.append(token(tokenDefs.MULT, "*"))
            i += 1
        elif char == "&":
            tokens.append(token(tokenDefs.AND, "&"))
            i += 1
        elif char == ",":
            tokens.append(token(tokenDefs.COMMA, ","))
            i += 1
        elif char == "[":
            tokens.append(token(tokenDefs.LBRACKET, "["))
            i += 1
        elif char == "]":
            tokens.append(token(tokenDefs.RBRACKET, "]"))
            i += 1
        elif char == ".":
            tokens.append(token(tokenDefs.DOT, "."))
            i += 1
        elif char == "|":
            tokens.append(token(tokenDefs.OR, "|"))
            i += 1
        elif char == "<":
            if i+1 < len(src) and src[i + 1] == "=":
                tokens.append(token(tokenDefs.LESSEQ, "<="))
                i += 2
            else:
                tokens.append(token(tokenDefs.LESS, "<"))
                i += 1
        elif char == ">":
            if i+1 < len(src) and src[i + 1] == "=":
                tokens.append(token(tokenDefs.GREATEQ, ">="))
                i += 2
            else:
                tokens.append(token(tokenDefs.GREATER, ">"))
                i += 1
        elif char == "!":
            if i+1 < len(src) and src[i + 1] == "=":
                tokens.append(token(tokenDefs.NOTEQ, "!="))
                i += 2
            else:
                tokens.append(token(tokenDefs.NOT, "!"))
                i += 1

        elif char == "=":
            if i+1 < len(src) and src[i + 1] == "=":
                tokens.append(token(tokenDefs.EQUAL_EQUAL, "=="))
                i += 2
            else:
                tokens.append(token(tokenDefs.EQUAL, "="))
                i += 1
        elif char.isdigit():
            start = i
            while i < len(src) and src[i].isdigit():
                i += 1
            if src[i] == ".":
                i += 1
                while i < len(src) and src[i].isdigit():
                    i += 1
                tokens.append(token(tokenDefs.FLOAT_LITERAL, src[start:i]))
            else:
                tokens.append(token(tokenDefs.INT_LITERAL, src[start:i]))

        elif char.isalpha() or char == "_":
                start = i
                while i < len(src) and (src[i].isalpha() or src[i] == "_"):
                    i += 1
                tok = src[start:i]
                tok_type = KEYWORDS.get(tok, tokenDefs.IDENTIFIER)
                tokens.append(token(tok_type, tok))

        elif char == "~":
            i += 1
            start = i
            while i < len(src) and (src[i].isalpha() or src[i] == "_" or src[i] == "/" or src[i] == "."):
                i += 1
            tok = src[start:i]
            tok_type = KEYWORDS.get(tok, tokenDefs.IDENTIFIER)
            tokens.append(token(tok_type, "~" + tok))
            i += 1
            while src[i] in " \n\t\r":
                i += 1
            if src[i] == "{":
                tokens.append(token(tokenDefs.LBRACE, "{"))
                i += 1
            start = i
            while i < len(src) and (src[i] != "}"):
                i += 1
            tok = src[start:i]
            tokens.append(token(tokenDefs.STR_LITERAL, tok))
            if src[i] == "}":
                tokens.append(token(tokenDefs.RBRACE, "}"))
                i += 1
            if src[i] == ";":
                tokens.append(token(tokenDefs.SEMICOLON, ";"))
                i += 1
        elif char == '"':
            i += 1
            string = []
            while i < len(src) and (src[i] != '"'):
                if src[i] == "\\":
                    i += 1
                    if i >= len(src):
                        raise SyntaxError()
                    elif src[i] == "n":
                        string.append('\n')
                    elif src[i] == "t":
                        string.append('\t')
                    elif src[i] == "\\":
                        string.append("\\")
                    else:
                        raise SyntaxError(f"Unknown escape sequence: \\{src[i]}")
                else:
                    string.append(src[i])
                i += 1
            tokens.append(token(tokenDefs.STR_LITERAL, "".join(string)))
            i += 1
        else:
            raise SyntaxError(f"Unexpected character: {char}")

    tokens.append(token(tokenDefs.EOF, ""))
    return tokens

@dataclass
class Expr:
    pass

@dataclass
class Literal(Expr):
    value: int | bool

@dataclass
class Variable(Expr):
    name: str

@dataclass
class BinaryExpr(Expr):
    left: Expr
    right: Expr
    type: tokenDefs

@dataclass
class InputExpr(Expr):
    text: str | None = None

@dataclass
class UnitExpr(Expr):
    op: Expr
    value: tokenDefs

@dataclass
class CallExpr(Expr):
    name: str
    args: list | None = None

@dataclass
class Stmnt:
    pass

@dataclass
class VarInit(Stmnt):
    var_type: int | bool
    name: Variable
    value: Literal

@dataclass
class VarAssign(Stmnt):
    name: str
    value: Expr

@dataclass
class PrintStatement(Stmnt):
    text: Literal

@dataclass
class IfStatement(Stmnt):
    condition: BinaryExpr
    body: list
    else_body: list | None = None

@dataclass
class WhileStatement(Stmnt):
    condition: BinaryExpr
    body: list

@dataclass
class FuncDecl(Stmnt):
    name: str
    params: list[tuple]
    return_type: tokenDefs
    body: list[Stmnt]

@dataclass
class ReturnStmnt(Stmnt):
    value: Expr

@dataclass
class IncludeStmnt(Stmnt):
    path: str

class Environment:
    values: dict
    parent: "Environment" | None = None

    def __init__(self, parent: Environment | None = None):
        self.values = {}
        self.parent = parent

    def define(self, name, value):
        self.values[name] = value

    def get(self, name):
        if name in self.values.keys():
            return self.values[name]
        elif self.parent is None:
            raise SyntaxError
        else:
            return self.parent.get(name)

    def assign(self, name, value):
        if name in self.values.keys():
            self.values[name] = value
        elif self.parent is None:
            raise SyntaxError
        else:
            return self.parent.assign(name, value)

class ReturnSignal(Exception):
    def __init__(self, value=None):
        self.value = value

class Parser:
    def __init__(self, tkn: list[token]):
        self._tokens = tkn
        self.pos = 0
    
    def peak(self):
        return self._tokens[self.pos]

    def advance(self):
        current = self._tokens[self.pos]
        self.pos += 1
        return current

    def consume(self, expected, error_msg="ERROR"):
        if not isinstance(expected, tuple):
            if self.peak().type == expected:
                current = self.advance()
                return current
            else:
                raise SyntaxError(error_msg)
        else:
            if self.peak().type in expected:
                current = self.advance()
                return current
            else:
                raise SyntaxError(error_msg)
    def parse(self):
        bod = []
        while self.peak().type != tokenDefs.EOF:
            bod.append(self._statements())
        return bod

    def _statements(self):
        typ = self.peak().type

        if typ in (tokenDefs.INT, tokenDefs.BOOL, tokenDefs.STR, tokenDefs.FLOAT):
            lex = self.advance().lexeme
            cur = self.consume(tokenDefs.IDENTIFIER, f"Wrong! AT POSITION {self.pos}")
            self.consume(tokenDefs.EQUAL)
            expression= self._expression()
            self.consume(tokenDefs.SEMICOLON, f"MISSING SEMICOLON AT POSITION {self.pos}")
            return VarInit(lex, cur.lexeme, expression)
        
        elif typ == tokenDefs.PRINT:
            self.advance()
            self.consume(tokenDefs.LPAREN, f"MISSING PARENTHESIS AT POSITION {self.pos}")
            expression = self._expression()
            self.consume(tokenDefs.RPAREN, f"MISSING PARENTHESIS AT POSITION {self.pos}")
            self.consume(tokenDefs.SEMICOLON, f"MISSING SEMICOLON AT POSITION {self.pos}")
            return PrintStatement(expression)
        elif typ == tokenDefs.IF:
            
            return self._parse_elif()
        elif typ == tokenDefs.IDENTIFIER:
            if self._tokens[self.pos + 1].type != tokenDefs.LPAREN:
                lex = self.consume(tokenDefs.IDENTIFIER, "Invalid.")
                self.consume(tokenDefs.EQUAL, "<Must be EQuals")
                value = self._expression()
                self.consume(tokenDefs.SEMICOLON, f"MISSING SEMICOLON AT POSITION {self.pos}")
                return VarAssign(lex.lexeme, value)
            else:
                expr = self._expression()  
                self.consume(tokenDefs.SEMICOLON, f"MISSING SEMICOLON AT POSITION {self.pos}")
                return expr
        elif typ == tokenDefs.WHILE:
            self.advance()
            self.consume(tokenDefs.LPAREN, "Expected '('")
            expression = self._expression()
            self.consume(tokenDefs.RPAREN, "Expected ')'")
            self.consume(tokenDefs.LBRACE, "Expected '{'")

            body = []
            while self.peak().type != tokenDefs.RBRACE:
                if self.peak().type == tokenDefs.EOF:
                    raise SyntaxError("Unclosed '{'")
                body.append(self._statements())
            self.consume(tokenDefs.RBRACE, "Expected '}'")
            return WhileStatement(expression, body)
        elif typ == tokenDefs.FN:
            self.advance()
            fn_type = self.consume((tokenDefs.INT, tokenDefs.STR, tokenDefs.BOOL, tokenDefs.VOID, tokenDefs.FLOAT), "Invalid return type. Must be int, str, bool or void.")
            fn_name = self.consume(tokenDefs.IDENTIFIER, "Expected function name").lexeme
            self.consume(tokenDefs.LPAREN, "Expected '('")
            params = []
            body = []
            if self.peak().type != tokenDefs.RPAREN:
                while self.peak().type != tokenDefs.RPAREN:
                    temp = self.consume((tokenDefs.INT, tokenDefs.STR, tokenDefs.BOOL, tokenDefs.FLOAT), "Invalid parameters. Must have type.")
                    param_name = self.consume(tokenDefs.IDENTIFIER, "Must include parameter names.")
                    params.append((temp.type, param_name.lexeme)) 
                    if self.peak().type == tokenDefs.COMMA:
                        self.consume(tokenDefs.COMMA, "MISSING SEPARATOR")
                    else:
                        break
            self.consume(tokenDefs.RPAREN, "Expected ')'")
            self.consume(tokenDefs.LBRACE, "Expected '{'")
            
            while self.peak().type != tokenDefs.RBRACE:
                if self.peak().type == tokenDefs.EOF:
                    raise SyntaxError("Unclosed '{'")
                body.append(self._statements())
            self.consume(tokenDefs.RBRACE, "Expected '}'")
            return FuncDecl(fn_name, params, fn_type, body)
        elif typ == tokenDefs.RETURN:
            exp = None
            self.advance()
            if self.peak().type != tokenDefs.SEMICOLON:
                exp = self._expression()
            self.consume(tokenDefs.SEMICOLON, f"MISSING SEMICOLON AT POSITION {self.pos}")
            return ReturnStmnt(exp) if exp is not None else ReturnStmnt()
        elif typ == tokenDefs.INCLUDE:
            self.advance()
            self.consume(tokenDefs.LBRACE, "Expected {")
            path = self.consume((tokenDefs.STR, tokenDefs.STR_LITERAL), "Expected path (str) for library.")
            self.consume(tokenDefs.RBRACE, "Expected }")
            self.consume(tokenDefs.SEMICOLON, "Expected ;")

            return IncludeStmnt(path)
        else:
            raise SyntaxError(f"Unexpected token: {self.peak().lexeme}")

    def _parse_elif(self):
        self.advance()
        self.consume(tokenDefs.LPAREN, "Expected '('")
        expression = self._expression()
        self.consume(tokenDefs.RPAREN, "Expected ')'")
        self.consume(tokenDefs.LBRACE, "Expected '{'")

        body = []
        while self.peak().type != tokenDefs.RBRACE:
            if self.peak().type == tokenDefs.EOF:
               raise SyntaxError("Unclosed '{'")
            body.append(self._statements())
        self.consume(tokenDefs.RBRACE, "Expected '}'")

        else_body = None
        if self.peak().type == tokenDefs.ELF:
            # Recursively parse the next 'elif' as a nested IfStatement!
            else_body = [self._parse_elif()]
        elif self.peak().type == tokenDefs.ELSE:
            self.advance()  # Consume 'else'
            self.consume(tokenDefs.LBRACE, "Expected '{' after 'else'")
            else_body = []
            while self.peak().type != tokenDefs.RBRACE:
                if self.peak().type == tokenDefs.EOF:
                    raise SyntaxError("Unclosed '{' in else")
                else_body.append(self._statements())
            self.consume(tokenDefs.RBRACE, "Expected '}' after else")

        return IfStatement(expression, body, else_body)

    def _primary(self):
        tok = self.advance()
        if tok.type == tokenDefs.INT_LITERAL:
            return Literal(int(tok.lexeme))
        elif tok.type == tokenDefs.TRUE:
            return Literal(True)
        elif tok.type == tokenDefs.FALSE:
            return Literal(False)
        elif tok.type == tokenDefs.IDENTIFIER:
            if self.peak().type != tokenDefs.LPAREN:
                return Variable(tok.lexeme)
            else:
                args = []
                self.consume(tokenDefs.LPAREN, "Expected '('")
                if self.peak().type != tokenDefs.RPAREN:
                    while self.peak().type != tokenDefs.RPAREN:
                        temp = self._expression()
                        if self.peak().type == tokenDefs.COMMA:
                            self.advance()
                        args.append(temp)
                else:
                    args = []
                self.consume(tokenDefs.RPAREN, "Expected ')'")
                
                return CallExpr(tok.lexeme,args)
        elif tok.type == tokenDefs.INPUT:
            self.consume(tokenDefs.LPAREN, "Expected '(' after 'input'")
            text = None
            if self.peak().type in (tokenDefs.IDENTIFIER, tokenDefs.BOOL, tokenDefs.INT, tokenDefs.STR, tokenDefs.FLOAT, tokenDefs.INT_LITERAL, tokenDefs.STR_LITERAL, tokenDefs.FLOAT_LITERAL):
                text = self.advance()
            self.consume(tokenDefs.RPAREN, "Expected ')' after 'input('")
            return InputExpr(text)
        elif tok.type == tokenDefs.STR_LITERAL:
            return Literal(str(tok.lexeme))
        elif tok.type == tokenDefs.FLOAT_LITERAL:
            return Literal(float(tok.lexeme))
        elif tok.type == tokenDefs.LPAREN:
            expr = self._expression()
            self.consume(tokenDefs.RPAREN, "Expected ')' after expression")
            return expr
        else:
            raise SyntaxError

    def _expression(self):
        return self._logic_or()

    def _logic_or(self):
            left = self._logic_and()
            while self.peak().type == tokenDefs.OR:
               op = self.advance().type
               right = self._logic_and()
               left = BinaryExpr(left, right, op)
            return left

    def _logic_and(self):
        left = self._comparison()
        while self.peak().type == tokenDefs.AND:
            op = self.advance().type
            right = self._comparison()
            left = BinaryExpr(left, right, op)
        return left

    def _comparison(self):
      left = self._addition()
      while self.peak().type in (
          tokenDefs.EQUAL_EQUAL,
          tokenDefs.NOTEQ,
          tokenDefs.GREATER,
          tokenDefs.GREATEQ,
          tokenDefs.LESSEQ,
          tokenDefs.LESS,
      ):
        op = self.advance().type
        right = self._addition()
        left = BinaryExpr(left, right, op)
      return left

    def _addition(self):
        left = self._mult()
        while self.peak().type in (tokenDefs.PLUS, tokenDefs.MINUS):
            op = self.advance().type
            right = self._mult()
            left = BinaryExpr(left, right, op)
        return left

    def _mult(self):
        left = self._unary()
        while self.peak().type in (tokenDefs.MULT, tokenDefs.DIV):
            op = self.advance().type
            right = self._unary()
            left = BinaryExpr(left, right, op)
        return left

    def _unary(self):
        if self.peak().type in (tokenDefs.NOT, tokenDefs.MINUS):
            op = self.advance().type
            right = self._unary()
            return UnitExpr(op, right)
        return self._primary()

TYPE_MAP = {
    tokenDefs.INT: int,
    tokenDefs.BOOL: bool,
    tokenDefs.STR: str,
    tokenDefs.VOID: type(None),
    tokenDefs.FLOAT: float,
}

class Interpreter:
    def __init__(self):
        self.global_env = Environment()
        self.env = self.global_env
        self.functions = {}

    def _eval(self, expr: Expr):
        if isinstance(expr, Literal):
            return expr.value
        elif isinstance(expr, Variable):
            return self.env.get(expr.name)
        elif isinstance(expr, BinaryExpr):
            left_val = self._eval(expr.left)
            right_val = self._eval(expr.right)
            if expr.type == tokenDefs.EQUAL_EQUAL:
                return left_val == right_val
            elif expr.type == tokenDefs.GREATEQ:
                return left_val >= right_val
            elif expr.type == tokenDefs.GREATER:
                return left_val > right_val
            elif expr.type == tokenDefs.LESSEQ:
                return left_val <= right_val
            elif expr.type == tokenDefs.LESS:
                return left_val < right_val
            elif expr.type == tokenDefs.NOTEQ:
                return left_val != right_val
            elif expr.type == tokenDefs.PLUS:
                if type(left_val) is str or type(right_val) is str:
                    return str(left_val) + str(right_val)
                else:
                    return left_val + right_val
            elif expr.type == tokenDefs.MINUS:
                return left_val - right_val
            elif expr.type == tokenDefs.MULT:
                return left_val * right_val
            elif expr.type == tokenDefs.DIV:
                if type(left_val) is float or type(right_val) is float:
                    return left_val / right_val
                else:
                    return left_val // right_val
            elif expr.type == tokenDefs.AND:
                return bool(self._eval(expr.left)) and bool(self._eval(expr.right))
            elif expr.type == tokenDefs.OR:
                return bool(self._eval(expr.left)) or bool(self._eval(expr.right))
        elif isinstance(expr, InputExpr):
            prompt = ""
            if expr.text is not None:
                if expr.text.type == tokenDefs.IDENTIFIER:
                    # Look up the variable's stored value to use as the prompt
                    prompt = str(self.env.get(expr.text.lexeme))
                elif expr.text.type == tokenDefs.INT_LITERAL or expr.text.type == tokenDefs.STR_LITERAL or expr.text.type == tokenDefs.FLOAT_LITERAL:
                    prompt = expr.text.lexeme
            raw = input(prompt).strip()
            if raw == "true":
                return True
            elif raw == "false":
                return False
            try:
                return int(raw)
            except ValueError:
                try:
                    return float(raw)
                except ValueError:
                    return raw
                
        elif isinstance(expr, UnitExpr):
            right_val = self._eval(expr.value)
            if expr.op == tokenDefs.NOT:
                return not bool(right_val)
            elif expr.op == tokenDefs.MINUS:
                return -right_val
        elif isinstance(expr, CallExpr):
            func = self.functions[expr.name]
            if len(expr.args) == len(func.params):
                evaluated_args = []
                for arg in expr.args:
                    evaluated_args.append(self._eval(arg))
                local_env = Environment(parent=self.global_env)
                for i, val in enumerate(evaluated_args):
                    if type(val) == TYPE_MAP[func.params[i][0]]:
                        local_env.define(func.params[i][1], val)
                    else:
                        raise ValueError(f"Parameter {val} requires type {TYPE_MAP[func.params[i][0]]}")
                previous = self.env
                self.env = local_env
                try:
                    for statement in func.body:
                        self._execute(statement)
                except ReturnSignal as ret:
                    expected_return_type = func.return_type
                    returned_type = type(ret.value)
                    if TYPE_MAP[expected_return_type.type] != returned_type:
                        raise TypeError(f"Function {func.name} has invalid return type.")
                    return ret.value
                finally:
                    self.env = previous

                if func.return_type.type != tokenDefs.VOID:
                    raise TypeError(f"Function {func.name} does not return a value")
                return None
            else:
                raise SyntaxError(f"Function {func.name} expected {len(func.params)} parameters. Got {len(expr.args)}")
            
    def _execute(self, stmt: Stmnt):
        if isinstance(stmt, VarInit):
            val = self._eval(stmt.value)
            if (type(val) is int and stmt.var_type == "int") or (type(val) is bool and stmt.var_type == "bool") or (type(val) is str and stmt.var_type == "str") or (type(val) is float and stmt.var_type == "float"):
                self.env.define(stmt.name, val)
            else:
                raise TypeError(f"Cannot assign {type(val).__name__} ({val!r}) to {stmt.var_type} '{stmt.name}'")
        elif isinstance(stmt, PrintStatement):
            val = self._eval(stmt.text)
            print(val)
        elif isinstance(stmt, IfStatement):
            previous = self.env
            self.env = Environment(parent=previous)
            try:
                cond = self._eval(stmt.condition)
                if cond:
                    for statement in stmt.body:
                        self._execute(statement)
                else:
                    if stmt.else_body:
                        for statement in stmt.else_body:
                            self._execute(statement)
            finally:
                self.env = previous
        elif isinstance(stmt, WhileStatement):
                while self._eval(stmt.condition):
                    previous = self.env
                    try:
                        self.env = Environment(parent=previous)
                        for statement in stmt.body:
                            self._execute(statement)
                    finally:
                        self.env = previous
        elif isinstance(stmt, VarAssign):
            val = self._eval(stmt.value)    
            if type(val) is type(self.env.get(stmt.name)):
                self.env.assign(stmt.name, val)
            else:
                raise TypeError("Wrong type!")
        elif isinstance(stmt, FuncDecl):
            self.functions[stmt.name] = stmt
        elif isinstance(stmt, CallExpr):
            self._eval(stmt)
        elif isinstance(stmt, ReturnStmnt):
            val = self._eval(stmt.value) if stmt.value is not None else None
            raise ReturnSignal(val)
        elif isinstance(stmt, IncludeStmnt):
            with open(stmt.path.lexeme, 'r') as file:
                src = file.read()
            self.interpret(Parser(tokenize(src)).parse())

    def interpret(self, statements: list):
        for item in statements:
            self._execute(item)


def run_file(filepath: str):
    with open(filepath, "r", encoding="utf-8") as file:
        source_code = file.read()

    tokens = tokenize(source_code)
    ast = Parser(tokens).parse()
    Interpreter().interpret(ast)


if len(sys.argv) < 2:
    print("Usage: python main.py <filename>")
    sys.exit(1)
else:
    run_file(sys.argv[1])


## To do List:
## for statements, arrays, hashmaps?, OOP

## for arrays: syntax:
## type[]