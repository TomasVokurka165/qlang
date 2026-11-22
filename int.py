from __future__ import annotations

import sys
from dataclasses import dataclass
from enum import Enum, auto
from typing import Any


# ============================================================
# TOKENS
# ============================================================

class TokenType(Enum):
    # Single-character tokens
    LEFT_PAREN = auto()
    RIGHT_PAREN = auto()
    LEFT_BRACE = auto()
    RIGHT_BRACE = auto()
    COMMA = auto()
    DOT = auto()
    MINUS = auto()
    PLUS = auto()
    SEMICOLON = auto()
    SLASH = auto()
    STAR = auto()
    PERCENT = auto()

    # One or two character tokens
    BANG = auto()
    BANG_EQUAL = auto()
    EQUAL = auto()
    EQUAL_EQUAL = auto()
    GREATER = auto()
    GREATER_EQUAL = auto()
    LESS = auto()
    LESS_EQUAL = auto()

    # Literals
    IDENTIFIER = auto()
    STRING = auto()
    NUMBER = auto()

    # Keywords
    AND = auto()
    OR = auto()
    CLASS = auto()
    ELSE = auto()
    FALSE = auto()
    FOR = auto()
    FUN = auto()
    IF = auto()
    NIL = auto()
    PRINT = auto()
    RETURN = auto()
    THIS = auto()
    TRUE = auto()
    VAR = auto()
    WHILE = auto()

    EOF = auto()


KEYWORDS = {
    "and": TokenType.AND,
    "or": TokenType.OR,
    "class": TokenType.CLASS,
    "else": TokenType.ELSE,
    "false": TokenType.FALSE,
    "for": TokenType.FOR,
    "fun": TokenType.FUN,
    "if": TokenType.IF,
    "nil": TokenType.NIL,
    "print": TokenType.PRINT,
    "return": TokenType.RETURN,
    "this": TokenType.THIS,
    "true": TokenType.TRUE,
    "var": TokenType.VAR,
    "while": TokenType.WHILE,
}


@dataclass
class Token:
    type: TokenType
    lexeme: str
    literal: Any
    line: int

    def __str__(self) -> str:
        return self.lexeme


# ============================================================
# ERRORS
# ============================================================

class LanguageError(Exception):
    pass


class ScanError(LanguageError):
    pass


class ParseError(LanguageError):
    pass


class RuntimeLanguageError(LanguageError):
    def __init__(self, token: Token, message: str):
        super().__init__(f"[line {token.line}] Runtime error at '{token.lexeme}': {message}")
        self.token = token


# ============================================================
# LEXER
# ============================================================

class Lexer:
    def __init__(self, source: str):
        self.source = source
        self.tokens: list[Token] = []
        self.start = 0
        self.current = 0
        self.line = 1

    def scan_tokens(self) -> list:
        while not self.is_at_end():
            self.start = self.current
            self.scan_token()

        self.tokens.append(Token(TokenType.EOF, "", None, self.line))
        return self.tokens

    def scan_token(self) -> None:
        char = self.advance()

        single_character_tokens = {
            "(": TokenType.LEFT_PAREN,
            ")": TokenType.RIGHT_PAREN,
            "{": TokenType.LEFT_BRACE,
            "}": TokenType.RIGHT_BRACE,
            ",": TokenType.COMMA,
            ".": TokenType.DOT,
            "-": TokenType.MINUS,
            "+": TokenType.PLUS,
            ";": TokenType.SEMICOLON,
            "*": TokenType.STAR,
            "%": TokenType.PERCENT,
        }

        if char in single_character_tokens:
            self.add_token(single_character_tokens[char])
        elif char == "!":
            self.add_token(
                TokenType.BANG_EQUAL if self.match("=") else TokenType.BANG
            )
        elif char == "=":
            self.add_token(
                TokenType.EQUAL_EQUAL if self.match("=") else TokenType.EQUAL
            )
        elif char == "<":
            self.add_token(
                TokenType.LESS_EQUAL if self.match("=") else TokenType.LESS
            )
        elif char == ">":
            self.add_token(
                TokenType.GREATER_EQUAL if self.match("=") else TokenType.GREATER
            )
        elif char == "/":
            self.scan_slash()
        elif char in {" ", "\r", "\t"}:
            pass
        elif char == "\n":
            self.line += 1
        elif char == '"':
            self.scan_string()
        elif char.isdigit():
            self.scan_number()
        elif char.isalpha() or char == "_":
            self.scan_identifier()
        else:
            raise ScanError(
                f"[line {self.line}] Unexpected character: {char!r}"
            )

    def scan_slash(self) -> None:
        # Single-line comment
        if self.match("/"):
            while self.peek() != "\n" and not self.is_at_end():
                self.advance()

        # Block comment
        elif self.match("*"):
            self.scan_block_comment()

        else:
            self.add_token(TokenType.SLASH)

    def scan_block_comment(self) -> None:
        while not self.is_at_end():
            if self.peek() == "*" and self.peek_next() == "/":
                self.advance()
                self.advance()
                return

            if self.peek() == "\n":
                self.line += 1

            self.advance()

        raise ScanError(f"[line {self.line}] Unterminated block comment.")

    def scan_string(self) -> None:
        while self.peek() != '"' and not self.is_at_end():
            if self.peek() == "\n":
                self.line += 1
            self.advance()

        if self.is_at_end():
            raise ScanError(f"[line {self.line}] Unterminated string.")

        # Closing quote
        self.advance()

        value = self.source[self.start + 1:self.current - 1]
        self.add_token(TokenType.STRING, value)

    def scan_number(self) -> None:
        while self.peek().isdigit():
            self.advance()

        if self.peek() == "." and self.peek_next().isdigit():
            self.advance()

            while self.peek().isdigit():
                self.advance()

        value = float(self.source[self.start:self.current])
        self.add_token(TokenType.NUMBER, value)

    def scan_identifier(self) -> None:
        while self.peek().isalnum() or self.peek() == "_":
            self.advance()

        text = self.source[self.start:self.current]
        token_type = KEYWORDS.get(text, TokenType.IDENTIFIER)
        self.add_token(token_type)

    def match(self, expected: str) -> bool:
        if self.is_at_end() or self.source[self.current] != expected:
            return False

        self.current += 1
        return True

    def peek(self) -> str:
        if self.is_at_end():
            return "\0"
        return self.source[self.current]

    def peek_next(self) -> str:
        if self.current + 1 >= len(self.source):
            return "\0"
        return self.source[self.current + 1]

    def advance(self) -> str:
        char = self.source[self.current]
        self.current += 1
        return char

    def add_token(self, token_type: TokenType, literal: Any = None) -> None:
        lexeme = self.source[self.start:self.current]
        self.tokens.append(Token(token_type, lexeme, literal, self.line))

    def is_at_end(self) -> bool:
        return self.current >= len(self.source)


# ============================================================
# ABSTRACT SYNTAX TREE
# ============================================================

class Expr:
    pass


@dataclass
class Literal(Expr):
    value: Any


@dataclass
class Grouping(Expr):
    expression: Expr


@dataclass
class Unary(Expr):
    operator: Token
    right: Expr


@dataclass
class Binary(Expr):
    left: Expr
    operator: Token
    right: Expr


@dataclass
class Logical(Expr):
    left: Expr
    operator: Token
    right: Expr


@dataclass
class Variable(Expr):
    name: Token


@dataclass
class Assign(Expr):
    name: Token
    value: Expr


@dataclass
class Call(Expr):
    callee: Expr
    parenthesis: Token
    arguments: list[Expr]


@dataclass
class Get(Expr):
    object: Expr
    name: Token


@dataclass
class SetExpr(Expr):
    object: Expr
    name: Token
    value: Expr


@dataclass
class This(Expr):
    keyword: Token


class Stmt:
    pass


@dataclass
class ExpressionStmt(Stmt):
    expression: Expr


@dataclass
class PrintStmt(Stmt):
    expression: Expr


@dataclass
class VarStmt(Stmt):
    name: Token
    initializer: Expr | None


@dataclass
class BlockStmt(Stmt):
    statements: list[Stmt]


@dataclass
class IfStmt(Stmt):
    condition: Expr
    then_branch: Stmt
    else_branch: Stmt | None


@dataclass
class WhileStmt(Stmt):
    condition: Expr
    body: Stmt


@dataclass
class FunctionStmt(Stmt):
    name: Token
    parameters: list[Token]
    body: list[Stmt]


@dataclass
class ReturnStmt(Stmt):
    keyword: Token
    value: Expr | None


@dataclass
class ClassStmt(Stmt):
    name: Token
    methods: list[FunctionStmt]


# ============================================================
# PARSER
# ============================================================

class Parser:
    MAX_PARAMETERS = 255

    def __init__(self, tokens: list[Token]):
        self.tokens = tokens
        self.current = 0

    def parse(self) -> list:
        statements: list[Stmt] = []
        while not self.is_at_end():
            statements.append(self.declaration())

        return statements

    def declaration(self) -> Stmt:
        if self.match(TokenType.CLASS):
            return self.class_declaration()

        if self.match(TokenType.FUN):
            return self.function("function")

        if self.match(TokenType.VAR):
            return self.var_declaration()

        return self.statement()

    def class_declaration(self) -> ClassStmt:
        name = self.consume(
            TokenType.IDENTIFIER,
            "Expected class name."
        )

        self.consume(
            TokenType.LEFT_BRACE,
            "Expected '{' before class body."
        )

        methods: list[FunctionStmt] = []

        while not self.check(TokenType.RIGHT_BRACE) and not self.is_at_end():
            methods.append(self.function("method"))

        self.consume(
            TokenType.RIGHT_BRACE,
            "Expected '}' after class body."
        )

        return ClassStmt(name, methods)

    def function(self, kind: str) -> FunctionStmt:
        name = self.consume(
            TokenType.IDENTIFIER,
            f"Expected {kind} name."
        )

        self.consume(
            TokenType.LEFT_PAREN,
            f"Expected '(' after {kind} name."
        )

        parameters: list[Token] = []

        if not self.check(TokenType.RIGHT_PAREN):
            while True:
                if len(parameters) >= self.MAX_PARAMETERS:
                    raise self.error(
                        self.peek(),
                        f"Cannot have more than {self.MAX_PARAMETERS} parameters."
                    )

                parameters.append(
                    self.consume(
                        TokenType.IDENTIFIER,
                        "Expected parameter name."
                    )
                )

                if not self.match(TokenType.COMMA):
                    break

        self.consume(
            TokenType.RIGHT_PAREN,
            "Expected ')' after parameters."
        )

        self.consume(
            TokenType.LEFT_BRACE,
            f"Expected '{{' before {kind} body."
        )

        body = self.block()
        return FunctionStmt(name, parameters, body)

    def var_declaration(self) -> VarStmt:
        name = self.consume(
            TokenType.IDENTIFIER,
            "Expected variable name."
        )

        initializer = None

        if self.match(TokenType.EQUAL):
            initializer = self.expression()

        self.consume(
            TokenType.SEMICOLON,
            "Expected ';' after variable declaration."
        )

        return VarStmt(name, initializer)

    def statement(self) -> Stmt:
        if self.match(TokenType.FOR):
            return self.for_statement()

        if self.match(TokenType.IF):
            return self.if_statement()

        if self.match(TokenType.PRINT):
            return self.print_statement()

        if self.match(TokenType.RETURN):
            return self.return_statement()

        if self.match(TokenType.WHILE):
            return self.while_statement()

        if self.match(TokenType.LEFT_BRACE):
            return BlockStmt(self.block())

        return self.expression_statement()

    def for_statement(self) -> Stmt:
        self.consume(TokenType.LEFT_PAREN, "Expected '(' after 'for'.")

        if self.match(TokenType.SEMICOLON):
            initializer = None
        elif self.match(TokenType.VAR):
            initializer = self.var_declaration()
        else:
            initializer = self.expression_statement()

        condition = None
        if not self.check(TokenType.SEMICOLON):
            condition = self.expression()

        self.consume(
            TokenType.SEMICOLON,
            "Expected ';' after loop condition."
        )

        increment = None
        if not self.check(TokenType.RIGHT_PAREN):
            increment = self.expression()

        self.consume(
            TokenType.RIGHT_PAREN,
            "Expected ')' after for clauses."
        )

        body = self.statement()

        # Transform:
        #
        # for (initializer; condition; increment) body
        #
        # into:
        #
        # {
        #     initializer;
        #     while (condition) {
        #         body;
        #         increment;
        #     }
        # }

        if increment is not None:
            body = BlockStmt([
                body,
                ExpressionStmt(increment),
            ])

        if condition is None:
            condition = Literal(True)

        body = WhileStmt(condition, body)

        if initializer is not None:
            body = BlockStmt([
                initializer,
                body,
            ])

        return body

    def if_statement(self) -> IfStmt:
        self.consume(TokenType.LEFT_PAREN, "Expected '(' after 'if'.")
        condition = self.expression()
        self.consume(TokenType.RIGHT_PAREN, "Expected ')' after condition.")

        then_branch = self.statement()
        else_branch = None

        if self.match(TokenType.ELSE):
            else_branch = self.statement()

        return IfStmt(condition, then_branch, else_branch)

    def while_statement(self) -> WhileStmt:
        self.consume(TokenType.LEFT_PAREN, "Expected '(' after 'while'.")
        condition = self.expression()
        self.consume(TokenType.RIGHT_PAREN, "Expected ')' after condition.")

        body = self.statement()
        return WhileStmt(condition, body)

    def print_statement(self) -> PrintStmt:
        value = self.expression()
        self.consume(TokenType.SEMICOLON, "Expected ';' after value.")
        return PrintStmt(value)

    def return_statement(self) -> ReturnStmt:
        keyword = self.previous()
        value = None

        if not self.check(TokenType.SEMICOLON):
            value = self.expression()

        self.consume(
            TokenType.SEMICOLON,
            "Expected ';' after return value."
        )

        return ReturnStmt(keyword, value)

    def expression_statement(self) -> ExpressionStmt:
        expression = self.expression()
        self.consume(TokenType.SEMICOLON, "Expected ';' after expression.")
        return ExpressionStmt(expression)

    def block(self) -> list:
        statements: list[Stmt] = []

        while not self.check(TokenType.RIGHT_BRACE) and not self.is_at_end():
            statements.append(self.declaration())

        self.consume(TokenType.RIGHT_BRACE, "Expected '}' after block.")
        return statements

    def expression(self) -> Expr:
        return self.assignment()

    def assignment(self) -> Expr:
        expression = self.logical_or()

        if self.match(TokenType.EQUAL):
            equals = self.previous()
            value = self.assignment()

            if isinstance(expression, Variable):
                return Assign(expression.name, value)

            if isinstance(expression, Get):
                return SetExpr(expression.object, expression.name, value)

            raise self.error(equals, "Invalid assignment target.")

        return expression

    def logical_or(self) -> Expr:
        expression = self.logical_and()

        while self.match(TokenType.OR):
            operator = self.previous()
            right = self.logical_and()
            expression = Logical(expression, operator, right)

        return expression

    def logical_and(self) -> Expr:
        expression = self.equality()

        while self.match(TokenType.AND):
            operator = self.previous()
            right = self.equality()
            expression = Logical(expression, operator, right)

        return expression

    def equality(self) -> Expr:
        expression = self.comparison()

        while self.match(TokenType.BANG_EQUAL, TokenType.EQUAL_EQUAL):
            operator = self.previous()
            right = self.comparison()
            expression = Binary(expression, operator, right)

        return expression

    def comparison(self) -> Expr:
        expression = self.term()

        while self.match(
            TokenType.GREATER,
            TokenType.GREATER_EQUAL,
            TokenType.LESS,
            TokenType.LESS_EQUAL,
        ):
            operator = self.previous()
            right = self.term()
            expression = Binary(expression, operator, right)

        return expression

    def term(self) -> Expr:
        expression = self.factor()

        while self.match(TokenType.MINUS, TokenType.PLUS):
            operator = self.previous()
            right = self.factor()
            expression = Binary(expression, operator, right)

        return expression

    def factor(self) -> Expr:
        expression = self.unary()

        while self.match(
            TokenType.SLASH,
            TokenType.STAR,
            TokenType.PERCENT,
        ):
            operator = self.previous()
            right = self.unary()
            expression = Binary(expression, operator, right)

        return expression

    def unary(self) -> Expr:
        if self.match(TokenType.BANG, TokenType.MINUS):
            operator = self.previous()
            right = self.unary()
            return Unary(operator, right)

        return self.call()

    def call(self) -> Expr:
        expression = self.primary()

        while True:
            if self.match(TokenType.LEFT_PAREN):
                expression = self.finish_call(expression)
            elif self.match(TokenType.DOT):
                name = self.consume(
                    TokenType.IDENTIFIER,
                    "Expected property name after '.'."
                )
                expression = Get(expression, name)
            else:
                break

        return expression

    def finish_call(self, callee: Expr) -> Expr:
        arguments: list[Expr] = []

        if not self.check(TokenType.RIGHT_PAREN):
            while True:
                if len(arguments) >= self.MAX_PARAMETERS:
                    raise self.error(
                        self.peek(),
                        f"Cannot have more than {self.MAX_PARAMETERS} arguments."
                    )

                arguments.append(self.expression())

                if not self.match(TokenType.COMMA):
                    break

        parenthesis = self.consume(
            TokenType.RIGHT_PAREN,
            "Expected ')' after arguments."
        )

        return Call(callee, parenthesis, arguments)

    def primary(self) -> Expr:
        if self.match(TokenType.FALSE):
            return Literal(False)

        if self.match(TokenType.TRUE):
            return Literal(True)

        if self.match(TokenType.NIL):
            return Literal(None)

        if self.match(TokenType.NUMBER, TokenType.STRING):
            return Literal(self.previous().literal)

        if self.match(TokenType.THIS):
            return This(self.previous())

        if self.match(TokenType.IDENTIFIER):
            return Variable(self.previous())

        if self.match(TokenType.LEFT_PAREN):
            expression = self.expression()
            self.consume(
                TokenType.RIGHT_PAREN,
                "Expected ')' after expression."
            )
            return Grouping(expression)

        raise self.error(self.peek(), "Expected expression.")

    def match(self, *types: TokenType) -> bool:
        for token_type in types:
            if self.check(token_type):
                self.advance()
                return True
        return False

    def consume(self, token_type: TokenType, message: str) -> Token:
        if self.check(token_type):
            return self.advance()

        raise self.error(self.peek(), message)

    def check(self, token_type: TokenType) -> bool:
        if self.is_at_end():
            return token_type == TokenType.EOF

        return self.peek().type == token_type

    def advance(self) -> Token:
        if not self.is_at_end():
            self.current += 1
        return self.previous()

    def is_at_end(self) -> bool:
        return self.peek().type == TokenType.EOF

    def peek(self) -> Token:
        return self.tokens[self.current]

    def previous(self) -> Token:
        return self.tokens[self.current - 1]

    @staticmethod
    def error(token: Token, message: str) -> ParseError:
        location = "end" if token.type == TokenType.EOF else token.lexeme
        return ParseError(
            f"[line {token.line}] Parse error at '{location}': {message}"
        )


# ============================================================
# ENVIRONMENTS AND SCOPING
# ============================================================

class Environment:
    def __init__(self, enclosing: Environment | None = None):
        self.enclosing = enclosing
        self.values: dict[str, Any] = {}

    def define(self, name: str, value: Any) -> None:
        self.values[name] = value

    def get(self, name: Token) -> Any:
        if name.lexeme in self.values:
            return self.values[name.lexeme]

        if self.enclosing is not None:
            return self.enclosing.get(name)

        raise RuntimeLanguageError(
            name,
            f"Undefined variable '{name.lexeme}'."
        )

    def assign(self, name: Token, value: Any) -> None:
        if name.lexeme in self.values:
            self.values[name.lexeme] = value
            return

        if self.enclosing is not None:
            self.enclosing.assign(name, value)
            return

        raise RuntimeLanguageError(
            name,
            f"Undefined variable '{name.lexeme}'."
        )


# ============================================================
# FUNCTIONS AND CLASSES
# ============================================================

class Callable:
    def arity(self) -> int:
        raise NotImplementedError

    def call(self, interpreter: Interpreter, arguments: list[Any]) -> Any:
        raise NotImplementedError


class ReturnSignal(Exception):
    def __init__(self, value: Any):
        super().__init__()
        self.value = value


class UserFunction(Callable):
    def __init__(
        self,
        declaration: FunctionStmt,
        closure: Environment,
        is_initializer: bool = False,
    ):
        self.declaration = declaration
        self.closure = closure
        self.is_initializer = is_initializer

    def bind(self, instance: Instance) -> UserFunction:
        environment = Environment(self.closure)
        environment.define("this", instance)

        return UserFunction(
            self.declaration,
            environment,
            self.is_initializer,
        )

    def arity(self) -> int:
        return len(self.declaration.parameters)

    def call(self, interpreter: Interpreter, arguments: list[Any]) -> Any:
        environment = Environment(self.closure)

        for parameter, argument in zip(
            self.declaration.parameters,
            arguments,
        ):
            environment.define(parameter.lexeme, argument)

        try:
            interpreter.execute_block(
                self.declaration.body,
                environment,
            )
        except ReturnSignal as signal:
            if self.is_initializer:
                return self.closure.values["this"]
            return signal.value

        if self.is_initializer:
            return self.closure.values["this"]

        return None

    def __str__(self) -> str:
        return f"<function {self.declaration.name.lexeme}>"


class LangClass(Callable):
    def __init__(self, name: str, methods: dict[str, UserFunction]):
        self.name = name
        self.methods = methods

    def find_method(self, name: str) -> UserFunction | None:
        return self.methods.get(name)

    def arity(self) -> int:
        initializer = self.find_method("init")
        return 0 if initializer is None else initializer.arity()

    def call(self, interpreter: Interpreter, arguments: list[Any]) -> Any:
        instance = Instance(self)

        initializer = self.find_method("init")
        if initializer is not None:
            initializer.bind(instance).call(interpreter, arguments)

        return instance

    def __str__(self) -> str:
        return self.name


class Instance:
    def __init__(self, klass: LangClass):
        self.klass = klass
        self.fields: dict[str, Any] = {}

    def get(self, name: Token) -> Any:
        if name.lexeme in self.fields:
            return self.fields[name.lexeme]

        method = self.klass.find_method(name.lexeme)
        if method is not None:
            return method.bind(self)

        raise RuntimeLanguageError(
            name,
            f"Undefined property '{name.lexeme}'."
        )

    def set(self, name: Token, value: Any) -> None:
        self.fields[name.lexeme] = value

    def __str__(self) -> str:
        return f"<{self.klass.name} instance>"


# ============================================================
# INTERPRETER
# ============================================================

class Interpreter:
    def __init__(self):
        self.globals = Environment()
        self.environment = self.globals

    def interpret(self, statements: list[Stmt]) -> None:
        for statement in statements:
            self.execute(statement)

    def execute(self, statement: Stmt) -> None:
        if isinstance(statement, ExpressionStmt):
            self.evaluate(statement.expression)
            return

        if isinstance(statement, PrintStmt):
            value = self.evaluate(statement.expression)
            print(self.stringify(value))
            return

        if isinstance(statement, VarStmt):
            value = None

            if statement.initializer is not None:
                value = self.evaluate(statement.initializer)

            self.environment.define(statement.name.lexeme, value)
            return

        if isinstance(statement, BlockStmt):
            self.execute_block(
                statement.statements,
                Environment(self.environment),
            )
            return

        if isinstance(statement, IfStmt):
            if self.is_truthy(self.evaluate(statement.condition)):
                self.execute(statement.then_branch)
            elif statement.else_branch is not None:
                self.execute(statement.else_branch)
            return

        if isinstance(statement, WhileStmt):
            while self.is_truthy(self.evaluate(statement.condition)):
                self.execute(statement.body)
            return

        if isinstance(statement, FunctionStmt):
            function = UserFunction(statement, self.environment)
            self.environment.define(statement.name.lexeme, function)
            return

        if isinstance(statement, ReturnStmt):
            value = None

            if statement.value is not None:
                value = self.evaluate(statement.value)

            raise ReturnSignal(value)

        if isinstance(statement, ClassStmt):
            self.environment.define(statement.name.lexeme, None)

            methods = {}

            for method in statement.methods:
                methods[method.name.lexeme] = UserFunction(
                    method,
                    self.environment,
                    is_initializer=method.name.lexeme == "init",
                )

            klass = LangClass(statement.name.lexeme, methods)
            self.environment.assign(statement.name, klass)
            return

        raise RuntimeError(f"Unknown statement: {statement!r}")

    def execute_block(
        self,
        statements: list[Stmt],
        environment: Environment,
    ) -> None:
        previous = self.environment

        try:
            self.environment = environment

            for statement in statements:
                self.execute(statement)
        finally:
            self.environment = previous

    def evaluate(self, expression: Expr) -> Any:
        if isinstance(expression, Literal):
            return expression.value

        if isinstance(expression, Grouping):
            return self.evaluate(expression.expression)

        if isinstance(expression, Variable):
            return self.environment.get(expression.name)

        if isinstance(expression, Assign):
            value = self.evaluate(expression.value)
            self.environment.assign(expression.name, value)
            return value

        if isinstance(expression, Unary):
            right = self.evaluate(expression.right)

            if expression.operator.type == TokenType.MINUS:
                self.check_number_operand(expression.operator, right)
                return -right

            if expression.operator.type == TokenType.BANG:
                return not self.is_truthy(right)

        if isinstance(expression, Logical):
            left = self.evaluate(expression.left)

            if expression.operator.type == TokenType.OR:
                if self.is_truthy(left):
                    return left
            else:
                if not self.is_truthy(left):
                    return left

            return self.evaluate(expression.right)

        if isinstance(expression, Binary):
            left = self.evaluate(expression.left)
            right = self.evaluate(expression.right)
            operator = expression.operator.type

            if operator == TokenType.PLUS:
                if self.is_number(left) and self.is_number(right):
                    return left + right

                if isinstance(left, str) and isinstance(right, str):
                    return left + right

                raise RuntimeLanguageError(
                    expression.operator,
                    "Operands to '+' must both be numbers or both be strings."
                )

            if operator == TokenType.MINUS:
                self.check_number_operands(expression.operator, left, right)
                return left - right

            if operator == TokenType.STAR:
                self.check_number_operands(expression.operator, left, right)
                return left * right

            if operator == TokenType.SLASH:
                self.check_number_operands(expression.operator, left, right)

                if right == 0:
                    raise RuntimeLanguageError(
                        expression.operator,
                        "Division by zero."
                    )

                return left / right

            if operator == TokenType.PERCENT:
                self.check_number_operands(expression.operator, left, right)

                if right == 0:
                    raise RuntimeLanguageError(
                        expression.operator,
                        "Modulo by zero."
                    )

                return left % right

            if operator == TokenType.GREATER:
                self.check_number_operands(expression.operator, left, right)
                return left > right

            if operator == TokenType.GREATER_EQUAL:
                self.check_number_operands(expression.operator, left, right)
                return left >= right

            if operator == TokenType.LESS:
                self.check_number_operands(expression.operator, left, right)
                return left < right

            if operator == TokenType.LESS_EQUAL:
                self.check_number_operands(expression.operator, left, right)
                return left <= right

            if operator == TokenType.EQUAL_EQUAL:
                return left == right

            if operator == TokenType.BANG_EQUAL:
                return left != right

        if isinstance(expression, Call):
            callee = self.evaluate(expression.callee)
            arguments = [
                self.evaluate(argument)
                for argument in expression.arguments
            ]

            if not isinstance(callee, Callable):
                raise RuntimeLanguageError(
                    expression.parenthesis,
                    "Can only call functions and classes."
                )

            expected = callee.arity()
            actual = len(arguments)

            if actual != expected:
                raise RuntimeLanguageError(
                    expression.parenthesis,
                    f"Expected {expected} arguments but received {actual}."
                )

            return callee.call(self, arguments)

        if isinstance(expression, Get):
            object_value = self.evaluate(expression.object)

            if isinstance(object_value, Instance):
                return object_value.get(expression.name)

            raise RuntimeLanguageError(
                expression.name,
                "Only class instances have properties."
            )

        if isinstance(expression, SetExpr):
            object_value = self.evaluate(expression.object)

            if not isinstance(object_value, Instance):
                raise RuntimeLanguageError(
                    expression.name,
                    "Only class instances have fields."
                )

            value = self.evaluate(expression.value)
            object_value.set(expression.name, value)
            return value

        if isinstance(expression, This):
            return self.environment.get(expression.keyword)

        raise RuntimeError(f"Unknown expression: {expression!r}")

    @staticmethod
    def is_truthy(value: Any) -> bool:
        if value is None:
            return False

        if isinstance(value, bool):
            return value

        return True

    @staticmethod
    def is_number(value: Any) -> bool:
        # bool is a subclass of int in Python, so explicitly exclude it.
        return isinstance(value, (int, float)) and not isinstance(value, bool)

    def check_number_operand(self, operator: Token, operand: Any) -> None:
        if not self.is_number(operand):
            raise RuntimeLanguageError(
                operator,
                "Operand must be a number."
            )

    def check_number_operands(
        self,
        operator: Token,
        left: Any,
        right: Any,
    ) -> None:
        if not self.is_number(left) or not self.is_number(right):
            raise RuntimeLanguageError(
                operator,
                "Operands must be numbers."
            )

    @staticmethod
    def stringify(value: Any) -> str:
        if value is None:
            return "nil"

        if value is True:
            return "true"

        if value is False:
            return "false"

        if isinstance(value, float) and value.is_integer():
            return str(int(value))

        return str(value)


# ============================================================
# FRONT END AND COMMAND-LINE INTERFACE
# ============================================================

class TreeWalkLanguage:
    def __init__(self):
        # Reusing the interpreter preserves globals in the REPL.
        self.interpreter = Interpreter()

    def run(self, source: str) -> None:
        tokens = Lexer(source).scan_tokens()
        statements = Parser(tokens).parse()
        self.interpreter.interpret(statements)


def run_file(path: str) -> None:
    language = TreeWalkLanguage()

    with open(path, "r", encoding="utf-8") as source_file:
        source = source_file.read()

    try:
        language.run(source)
    except LanguageError as error:
        print(error, file=sys.stderr)
        raise SystemExit(1)


def run_repl() -> None:
    language = TreeWalkLanguage()
    print("Tree-walk language REPL. Press Ctrl-D or Ctrl-Z to exit.")

    while True:
        try:
            line = input("> ")
        except EOFError:
            print()
            break

        if not line.strip():
            continue

        try:
            language.run(line)
        except LanguageError as error:
            print(error, file=sys.stderr)
        except ReturnSignal:
            print("Runtime error: 'return' used outside a function.", file=sys.stderr)


def main() -> None:
    if len(sys.argv) > 2:
        print("Usage: python treewalk.py [script]", file=sys.stderr)
        raise SystemExit(64)

    if len(sys.argv) == 2:
        run_file(sys.argv[1])
    else:
        run_repl()


if __name__ == "__main__":
    main()